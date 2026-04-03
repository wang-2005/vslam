#include <iostream>
#include <algorithm>
#include <fstream>
#include <chrono>

#include "rclcpp/rclcpp.hpp"
#include "rgbd-slam-node.hpp"

#include "System.h"

int main(int argc, char **argv)
{
    // 修改参数检查逻辑，允许不带参数运行
    std::string vocPath;
    std::string settingsPath;

    if(argc < 3)
    {
        // 如果没有输入参数，使用默认路径
        vocPath = "/home/wang/vision_slam/src/ORB_SLAM3_ROS2/vocabulary/ORBvoc.txt";
        settingsPath = "/home/wang/vision_slam/src/ORB_SLAM3_ROS2/config/rgb-d/berxel.yaml";
        std::cout << "使用默认路径进行启动..." << std::endl;
    }
    else
    {
        vocPath = argv[1];
        settingsPath = argv[2];
    }

    rclcpp::init(argc, argv);

    bool visualization = true;
    // 使用变量代替原来的 argv[1], argv[2]
    ORB_SLAM3::System SLAM(vocPath, settingsPath, ORB_SLAM3::System::RGBD, visualization);

    auto node = std::make_shared<RgbdSlamNode>(&SLAM);
    std::cout << "============================ " << std::endl;

    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;
}
