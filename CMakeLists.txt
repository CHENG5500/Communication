# cmake_minimum_required(VERSION 3.10)
# project(CommunProject)

# set(CMAKE_CXX_STANDARD 17)
# include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
# # 把 src 中所有 cpp 加进来
# file(GLOB SOURCES "src/*.cpp")

# add_executable(commun ${SOURCES})
# # 链接 pthread 库
# target_link_libraries(commun pthread)
# add_subdirectory(Qt_try1/qtgui)
# set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


cmake_minimum_required(VERSION 3.10)
project(CommunProject)
# 找到 Qt5 的 Widgets 模块
find_package(Qt5 REQUIRED COMPONENTS Widgets)
# 包含 Qt 宏和工具
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)


# 添加 include 路径
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# 源码文件 自动抓取 src/ 下所有 .cpp 文件
file(GLOB SRC_CPP_FILES src/*.cpp)

set(HEADERS
    include/qtgui.h
)
 
set(CMAKE_AUTOUIC_SEARCH_PATHS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui
)
set(UIS
    src/ui/qtgui.ui
)
# 添加资源文件（自动 RCC）
set(QRCS
    src/resources/qtgui.qrc
)

# 创建可执行文件
add_executable(qtgui ${SRC_CPP_FILES} ${HEADERS} ${UIS} ${QRCS})

# 链接 Qt
target_link_libraries(qtgui Qt5::Widgets pthread)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)