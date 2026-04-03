# ORB-SLAM3 项目介绍

## 项目简介

ORB-SLAM3 是一个先进的实时SLAM（同时定位与地图构建）库，能够使用单目、双目和RGB-D相机执行视觉、视觉-惯性和多地图SLAM，支持针孔和鱼眼镜头模型。在所有传感器配置下，ORB-SLAM3都具有与文献中最佳系统相当的鲁棒性，并且精度显著提高。

本项目是在ORB-SLAM3的基础上进行了修改和扩展，主要添加了ROS 2支持、berxel相机适配以及3D占据地图功能。

原始ORB-SLAM3由Carlos Campos、Richard Elvira、Juan J. Gómez Rodríguez、José M. M. Montiel和Juan D. Tardos等人开发。

## 主要功能

- **多传感器支持**：单目、双目、RGB-D相机，带或不带IMU
- **多镜头模型**：支持针孔和鱼眼镜头
- **多地图SLAM**：能够处理环境变化和重定位
- **实时性能**：在普通计算机上实现实时运行
- **高精度**：相比其他开源SLAM系统具有更高的精度
- **鲁棒性**：在各种环境条件下都能稳定运行
- **ROS 2支持**：添加了ROS 2接口，支持现代机器人系统
- **Berxel相机适配**：专门适配了Berxel相机的使用
- **3D占据地图**：集成了OctoMap库，支持生成3D占据地图
- **一键启动**：提供了方便的启动脚本，简化使用流程

## 适用场景

- **室内导航**：为机器人在室内环境中提供精确定位和导航能力
- **环境建模**：生成高精度的3D环境地图，用于虚拟仿真和规划
- **增强现实**：为AR应用提供准确的相机位姿估计
- **机器人SLAM**：为各类移动机器人提供自主定位和地图构建能力
- **无人机导航**：为无人机提供视觉定位和导航功能
- **室内测绘**：快速生成室内环境的3D地图，用于建筑和设施管理

## 项目优势

- **高度集成**：整合了ORB-SLAM3的强大功能和ROS 2的现代机器人生态系统
- **易于使用**：提供了一键启动脚本，简化了系统部署和使用流程
- **扩展能力**：支持多种传感器配置，适应不同应用场景
- **精确映射**：生成高精度的3D占据地图，为机器人导航和规划提供基础
- **实时性能**：在普通硬件上实现实时SLAM，降低了硬件要求
- **开源共享**：基于开源项目，鼓励社区贡献和改进

## 系统要求

- **操作系统**：Ubuntu 20.04 或更高版本（推荐，以支持ROS 2）
- **硬件**：推荐使用高性能计算机（如i7处理器）以确保实时性能
- **C++11或C++0x编译器**：使用C++11的新线程和chrono功能
- **Pangolin**：用于可视化和用户界面
- **OpenCV**：用于图像处理和特征提取，至少3.0版本（测试过3.2.0和4.4.0）
- **Eigen3**：g2o库的依赖项，至少3.1.0版本
- **Python**：用于计算轨迹与地面实况的对齐，需要Numpy模块
- **ROS 2**：用于处理相机输入和3D地图生成（推荐使用Foxy或Galactic版本）
- **OctoMap**：用于3D占据地图生成
- **Berxel相机驱动**：用于Berxel相机的使用

## 安装步骤

1. **克隆仓库**：
   ```
   git clone <本项目仓库地址> vision_slam
   cd vision_slam
   ```

2. **安装依赖项**：
   - 安装Pangolin：https://github.com/stevenlovegrove/Pangolin
   - 安装OpenCV：http://opencv.org
   - 安装Eigen3：http://eigen.tuxfamily.org
   - 安装Python和Numpy：
     ```
     sudo apt install libpython3-dev
     pip3 install numpy
     ```
   - 安装ROS 2：https://docs.ros.org/en/foxy/Installation.html（推荐Foxy或Galactic版本）
   - 安装OctoMap：
     ```
     sudo apt install ros-<ros2-distro>-octomap ros-<ros2-distro>-octomap-server
     ```
   - 安装Berxel相机驱动：请参考Berxel相机官方文档

3. **构建项目**：
   ```
   colcon build --symlink-install --packages-select orbslam3 --parallel-workers 1
   ```

   这将构建ORB-SLAM3库和ROS 2节点。

## 使用方法

### 使用Berxel相机

1. 确保Berxel相机已正确连接并安装了驱动
2. 运行ORB-SLAM3的RGB-D节点：
   ```
   ros2 run orbslam3 rgbd
   ```

### 3D占据地图生成

1. 先启动Berxel相机和ORB-SLAM3节点：
   ```
   ros2 run orbslam3 rgbd
   ```

2. 新建终端，启动OctoMap服务器：
   ```
   ros2 run octomap_server octomap_server_node --ros-args -p frame_id:=world -p resolution:=0.05 -p sensor_model.max_range:=3.0 -r cloud_in:=/berxel_cloudpoint
   ```

3. 打开RViz2进行可视化：
   ```
   rviz2 -d /home/wang/vision_slam/rviz/vslam.rviz
   ```

4. 保存生成的3D地图：
   ```
   ros2 run octomap_server octomap_saver_node -f /home/wang/vision_slam/my_room.ot
   ```

### 一键启动

使用提供的启动脚本一键启动所有组件：
```
ros2 launch orbslam3 qidong.launch.py
```

### 原始ORB-SLAM3使用方法

#### 使用自己的相机

1. 按照`Calibration_Tutorial.pdf`校准相机并编写校准文件`your_camera.yaml`
2. 修改提供的演示程序以适应您的特定相机模型并构建它
3. 使用USB3或适当的接口将相机连接到计算机
4. 运行ORB-SLAM3，例如对于D435i相机：
   ```
   ./Examples/Stereo-Inertial/stereo_inertial_realsense_D435i Vocabulary/ORBvoc.txt ./Examples/Stereo-Inertial/RealSense_D435i.yaml
   ```

#### EuRoC数据集示例

1. 从http://projects.asl.ethz.ch/datasets/doku.php?id=kmavvisualinertialdatasets下载序列（ASL格式）
2. 打开项目根目录中的脚本"euroc_examples.sh"，更改**pathDatasetEuroc**变量以指向数据集解压缩的目录
3. 执行以下脚本以处理所有传感器配置的所有序列：
   ```
   ./euroc_examples
   ```

#### TUM-VI数据集示例

1. 从https://vision.in.tum.de/data/datasets/visual-inertial-dataset下载序列并解压缩
2. 打开项目根目录中的脚本"tum_vi_examples.sh"，更改**pathDatasetTUM_VI**变量以指向数据集解压缩的目录
3. 执行以下脚本以处理所有传感器配置的所有序列：
   ```
   ./tum_vi_examples
   ```

## 许可证

ORB-SLAM3以GPLv3许可证发布。有关所有代码/库依赖项（及其相关许可证）的列表，请参阅Dependencies.md。

对于用于商业目的的ORB-SLAM3闭源版本，请联系作者：orbslam (at) unizar (dot) es。

## 引用

如果您在学术工作中使用ORB-SLAM3，请引用：

```
@article{ORBSLAM3_TRO,
  title={{ORB-SLAM3}: An Accurate Open-Source Library for Visual, Visual-Inertial 
           and Multi-Map {SLAM}},
  author={Campos, Carlos AND Elvira, Richard AND G\'omez, Juan J. AND Montiel, 
          Jos\'e M. M. AND Tard\'os, Juan D.},
  journal={IEEE Transactions on Robotics},
  volume={37},
  number={6},
  pages={1874-1890},
  year={2021}
 }
```

## 相关出版物

- [ORB-SLAM3] Carlos Campos, Richard Elvira, Juan J. Gómez Rodríguez, José M. M. Montiel and Juan D. Tardós, **ORB-SLAM3: An Accurate Open-Source Library for Visual, Visual-Inertial and Multi-Map SLAM**, *IEEE Transactions on Robotics 37(6):1874-1890, Dec. 2021*. 
- [IMU-Initialization] Carlos Campos, J. M. M. Montiel and Juan D. Tardós, **Inertial-Only Optimization for Visual-Inertial Initialization**, *ICRA 2020*. 
- [ORBSLAM-Atlas] Richard Elvira, J. M. M. Montiel and Juan D. Tardós, **ORBSLAM-Atlas: a robust and accurate multi-map system**, *IROS 2019*. 
- [ORBSLAM-VI] Raúl Mur-Artal, and Juan D. Tardós, **Visual-inertial monocular SLAM with map reuse**, IEEE Robotics and Automation Letters, vol. 2 no. 2, pp. 796-803, 2017. 
- [Stereo and RGB-D] Raúl Mur-Artal and Juan D. Tardós. **ORB-SLAM2: an Open-Source SLAM System for Monocular, Stereo and RGB-D Cameras**. *IEEE Transactions on Robotics,* vol. 33, no. 5, pp. 1255-1262, 2017. 
- [Monocular] Raúl Mur-Artal, José M. M. Montiel and Juan D. Tardós. **ORB-SLAM: A Versatile and Accurate Monocular SLAM System**. *IEEE Transactions on Robotics,* vol. 31, no. 5, pp. 1147-1163, 2015. (**2015 IEEE Transactions on Robotics Best Paper Award**). 
- [DBoW2 Place Recognition] Dorian Gálvez-López and Juan D. Tardós. **Bags of Binary Words for Fast Place Recognition in Image Sequences**. *IEEE Transactions on Robotics,* vol. 28, no. 5, pp. 1188-1197, 2012. 

## 联系信息

### 原始ORB-SLAM3项目
如果您有关于原始ORB-SLAM3的问题或建议，请联系项目作者：orbslam (at) unizar (dot) es。
更多信息请访问项目的GitHub仓库：https://github.com/UZ-SLAMLab/ORB_SLAM3

### 本项目维护
如果您有关于本项目修改和扩展部分的问题或建议，请联系本项目维护者。

更多信息请访问本项目的GitHub仓库：<本项目仓库地址>
