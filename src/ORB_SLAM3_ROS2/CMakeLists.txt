cmake_minimum_required(VERSION 3.8)
project(orbslam3)

# 编译配置
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic 
    -Wno-deprecated-copy
    -Wno-deprecated-declarations
  )
endif()

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 关键：添加 OpenGL 和 Pangolin 兼容性定义
add_definitions(-DEIGEN_IGNORE_DEPRECATED_MACROS)
add_definitions(-DGL_GLEXT_PROTOTYPES)  # 启用 OpenGL 扩展
add_definitions(-DGLFW_INCLUDE_GLEXT)     # 包含 GL 扩展

# ==================== 1. 查找 ROS2 依赖 ====================
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)
find_package(message_filters REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2 REQUIRED)
find_package(geometry_msgs REQUIRED)

# ==================== 2. 查找 OpenCV ====================
find_package(OpenCV REQUIRED)

# ==================== 3. 查找 Pangolin ====================
find_package(Pangolin REQUIRED)

# ==================== 4. 手动指定系统 Eigen 路径 ====================
set(EIGEN3_INCLUDE_DIR "/usr/include/eigen3")
message(STATUS "Using Eigen3 from: ${EIGEN3_INCLUDE_DIR}")

# ==================== 5. 配置 ORB_SLAM3 路径 ====================
set(ORB_SLAM3_DIR ${CMAKE_SOURCE_DIR}/../ORB_SLAM3)

# 头文件路径
include_directories(
  ${EIGEN3_INCLUDE_DIR}
  ${ORB_SLAM3_DIR}
  ${ORB_SLAM3_DIR}/include
  ${ORB_SLAM3_DIR}/include/CameraModels
  ${ORB_SLAM3_DIR}/Thirdparty/Sophus
  ${ORB_SLAM3_DIR}/Thirdparty/g2o
  ${ORB_SLAM3_DIR}/Thirdparty/DBoW2
  ${Pangolin_INCLUDE_DIRS}  # 添加 Pangolin 头文件路径
)

# ORB_SLAM3 库文件
set(ORB_SLAM3_LIBS
  ${ORB_SLAM3_DIR}/lib/libORB_SLAM3.so
  ${ORB_SLAM3_DIR}/Thirdparty/DBoW2/lib/libDBoW2.so
  ${ORB_SLAM3_DIR}/Thirdparty/g2o/lib/libg2o.so
)

# ==================== 6. 全局包含目录 ====================
include_directories(
  ${OpenCV_INCLUDE_DIRS}
  ${CMAKE_SOURCE_DIR}/include
)

# ==================== 7. 编译可执行文件 ====================
add_executable(mono
  src/monocular/mono.cpp
  src/monocular/monocular-slam-node.cpp
)

add_executable(stereo
  src/stereo/stereo.cpp
  src/stereo/stereo-slam-node.cpp
)

add_executable(rgbd
  src/rgbd/rgbd.cpp
  src/rgbd/rgbd-slam-node.cpp
)

add_executable(stereo-inertial
  src/stereo-inertial/stereo-inertial.cpp
  src/stereo-inertial/stereo-inertial-node.cpp
)

# ==================== 8. 链接库 ====================
# 关键：添加 Pangolin 和 OpenGL 库
set(OPENGL_LIBS GL GLU GLEW)

target_link_libraries(mono 
  ${OpenCV_LIBRARIES} 
  ${ORB_SLAM3_LIBS}
  ${Pangolin_LIBRARIES}
  ${OPENGL_LIBS}
)
ament_target_dependencies(mono rclcpp sensor_msgs cv_bridge image_transport)

target_link_libraries(stereo 
  ${OpenCV_LIBRARIES} 
  ${ORB_SLAM3_LIBS}
  ${Pangolin_LIBRARIES}
  ${OPENGL_LIBS}
)
ament_target_dependencies(stereo rclcpp sensor_msgs cv_bridge image_transport message_filters)

target_link_libraries(rgbd 
  ${OpenCV_LIBRARIES} 
  ${ORB_SLAM3_LIBS}
  ${Pangolin_LIBRARIES}
  ${OPENGL_LIBS}
)
ament_target_dependencies(rgbd rclcpp sensor_msgs cv_bridge image_transport message_filters tf2 tf2_ros geometry_msgs)

target_link_libraries(stereo-inertial 
  ${OpenCV_LIBRARIES} 
  ${ORB_SLAM3_LIBS}
  ${Pangolin_LIBRARIES}
  ${OPENGL_LIBS}
)
ament_target_dependencies(stereo-inertial rclcpp sensor_msgs cv_bridge image_transport)


# ==================== 9. 安装配置 ====================
install(TARGETS mono stereo rgbd stereo-inertial
  DESTINATION lib/${PROJECT_NAME})
  
install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

ament_package()
