# 指定CMake的最低版本
cmake_minimum_required(VERSION 3.5)

# 指定工程名
project(test_KtAutoCode LANGUAGES CXX)

# 指定包含当前路径
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# 设置Qt工具链的环境变量
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# 设置C++版本
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Qt库 
find_package(Qt5 COMPONENTS Widgets REQUIRED)

#添加头文件
include_directories (./public 
  ${KT_ROOT_CORE}/include
  ${KT_ROOT_VIEWER}/include
  ${KT_3rdParty}/spdlog/include
)

# add all files from current folder
aux_source_directory (./ PROJECT_SOURCES)

message(STATUS "PROJECT_SOURCES: ${PROJECT_SOURCES}")
# add to exe
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES}
test_KtAutoCodeDlg.ui
)
# 将项目中的源文件添加到列表中 

# link setting
target_link_directories(${PROJECT_NAME} PUBLIC 
${KT_ROOT_CORE}/lib
${KT_ROOT_VIEWER}/lib
  ${EXECUTABLE_OUTPUT_PATH}
)

# 将Qt库链接到目标中
target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Widgets
KtAutoCodeItf
)
