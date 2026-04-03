#include "rgbd-slam-node.hpp"

#include <opencv2/core/core.hpp>

using std::placeholders::_1;

RgbdSlamNode::RgbdSlamNode(ORB_SLAM3::System* pSLAM)
:   Node("ORB_SLAM3_ROS2"),
    m_SLAM(pSLAM)
{
    // 初始化广播器
    tf_broadcaster_ = std::make_shared<tf2_ros::TransformBroadcaster>(this);
    // 初始化点云发布者
    map_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>("orb_slam3_map_points", 10);
    rgb_sub = std::make_shared<message_filters::Subscriber<ImageMsg> >(this, "/color/color_raw");
    depth_sub = std::make_shared<message_filters::Subscriber<ImageMsg> >(this, "/depth/depth_raw");

    syncApproximate = std::make_shared<message_filters::Synchronizer<approximate_sync_policy> >(approximate_sync_policy(40), *rgb_sub, *depth_sub);
    syncApproximate->registerCallback(&RgbdSlamNode::GrabRGBD, this);

}

RgbdSlamNode::~RgbdSlamNode()
{
    // Stop all threads
    m_SLAM->Shutdown();

    // Save camera trajectory
    m_SLAM->SaveKeyFrameTrajectoryTUM("KeyFrameTrajectory.txt");
}

void RgbdSlamNode::GrabRGBD(const ImageMsg::SharedPtr msgRGB, const ImageMsg::SharedPtr msgD)
{
    RCLCPP_INFO(this->get_logger(), "Get Sync Image! RGB timestamp: %f", Utility::StampToSec(msgRGB->header.stamp));
    // Copy the ros rgb image message to cv::Mat.
    try
    {
        cv_ptrRGB = cv_bridge::toCvShare(msgRGB);
    }
    catch (cv_bridge::Exception& e)
    {
        RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
        return;
    }

    // Copy the ros depth image message to cv::Mat.
    try
    {
        cv_ptrD = cv_bridge::toCvShare(msgD);
    }
    catch (cv_bridge::Exception& e)
    {
        RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
        return;
    }

    // m_SLAM->TrackRGBD(cv_ptrRGB->image, cv_ptrD->image, Utility::StampToSec(msgRGB->header.stamp));
    
    // 调用 SLAM 算法并获取当前帧位姿 (Tcw 是从世界到相机的变换)
    Sophus::SE3f Tcw = m_SLAM->TrackRGBD(cv_ptrRGB->image, cv_ptrD->image, Utility::StampToSec(msgRGB->header.stamp));

    
    static int count = 0;
    if (m_SLAM->GetTrackingState() == ORB_SLAM3::Tracking::OK) {
        PublishTF(Tcw, msgRGB->header.stamp);
        
        if (count++ % 5 == 0) { // 每5帧更新一次 RViz 地图
            PublishMapPoints();
        }
    }
}

void RgbdSlamNode::PublishTF(const Sophus::SE3f& Tcw, const rclcpp::Time& stamp)
{
    Sophus::SE3f Twc_cv = Tcw.inverse();

    // 定义从 OpenCV 到 ROS 的转换矩阵
    Eigen::Matrix3f R_ros_cv;
    R_ros_cv << 0, 0, 1,
               -1, 0, 0,
                0,-1, 0;
    
    // 计算 ROS 坐标系下的旋转和位移
    Eigen::Matrix3f R_ros = R_ros_cv * Twc_cv.rotationMatrix() * R_ros_cv.transpose();
    Eigen::Vector3f t_ros = R_ros_cv * Twc_cv.translation();
    Eigen::Quaternionf q_ros(R_ros);

    geometry_msgs::msg::TransformStamped transform;
    transform.header.stamp = stamp;
    transform.header.frame_id = "world";
    // 注意：请确保此处没有任何类似 的额外字符
    transform.child_frame_id = "berxel_camera/berxel_base_link";

    transform.transform.translation.x = t_ros.x();
    transform.transform.translation.y = t_ros.y();
    transform.transform.translation.z = t_ros.z();

    transform.transform.rotation.x = q_ros.x();
    transform.transform.rotation.y = q_ros.y();
    transform.transform.rotation.z = q_ros.z();
    transform.transform.rotation.w = q_ros.w();

    tf_broadcaster_->sendTransform(transform);
}


void RgbdSlamNode::PublishMapPoints()
{
    std::vector<ORB_SLAM3::MapPoint*> all_mps = m_SLAM->GetAtlas()->GetAllMapPoints();
    if (all_mps.empty()) return;

    sensor_msgs::msg::PointCloud2 cloud_msg;
    cloud_msg.header.stamp = this->now();
    cloud_msg.header.frame_id = "world"; 
    
    cloud_msg.height = 1;
    cloud_msg.width = all_mps.size();
    cloud_msg.is_dense = false;
    cloud_msg.is_bigendian = false;

    sensor_msgs::PointCloud2Modifier modifier(cloud_msg);
    modifier.setPointCloud2FieldsByString(1, "xyz");
    modifier.resize(all_mps.size());

    sensor_msgs::PointCloud2Iterator<float> iter_x(cloud_msg, "x");
    sensor_msgs::PointCloud2Iterator<float> iter_y(cloud_msg, "y");
    sensor_msgs::PointCloud2Iterator<float> iter_z(cloud_msg, "z");

    // 在这里重新定义 R_ros_cv 矩阵，以便在循环中使用
    Eigen::Matrix3f R_ros_cv;
    R_ros_cv << 0, 0, 1,
               -1, 0, 0,
                0,-1, 0;

    for (auto mp : all_mps) {
        if (!mp || mp->isBad()) continue;
        
        Eigen::Vector3f pos_cv = mp->GetWorldPos();

        // 使用矩阵转换坐标点
        Eigen::Vector3f pos_ros = R_ros_cv * pos_cv; 

        *iter_x = pos_ros.x();
        *iter_y = pos_ros.y();
        *iter_z = pos_ros.z();

        ++iter_x; ++iter_y; ++iter_z;
    }

    map_pub_->publish(cloud_msg);
}
