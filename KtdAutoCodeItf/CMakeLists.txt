cmake_minimum_required(VERSION 3.5)
project(KtdAutoCodeItf LANGUAGES CXX)
message(">>============START KtdAutoCodeItf/" ${PROJECT_NAME} " ===================" )

# 设置C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# 设置Qt工具链的环境变量
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

IF (NOT (WIN32)) # windows 
  message(FATAL_ERROR "This app is only for win32!")
ENDIF () 

# 查找Qt库
find_package(Qt5 COMPONENTS Widgets Core REQUIRED)

#添加头文件
include_directories (./public 
  ${ROOT_DIR_CORE}/include
  ${ROOT_DIR_VIEWER}/include
  ${ROOT_DIR_3rdParty}/spdlog/include
  ${ROOT_DIR_3rdParty}/json/include
)

# 将项目中的源文件添加到列表中
set(PROJECT_SOURCES
public/KtdAutoCodeItf.h
public/KtdAutoCodeCore.h
KtdAutoCodeCore.cpp
public/KtdAutoCodeCheckBoxDelegate.h
KtdAutoCodeCheckBoxDelegate.cpp
public/KtdAutoCodeComboBoxDelegate.h
KtdAutoCodeComboBoxDelegate.cpp
public/KtdAutoCodeParam.h
KtdAutoCodeParam.cpp
public/KtdAutoCodeTableModel.h
KtdAutoCodeTableModel.cpp
public/KtinLoadDelegate.h
KtinLoadDelegate.cpp 
public/KtinError.h
public/KtinLoader.h
public/KtinFileLoader.h
KtinFileLoader.cpp
public/KtdAutoCodeItem.h
KtdAutoCodeItem.cpp
)

# set library
add_library(${PROJECT_NAME} SHARED 
 ${PROJECT_SOURCES}
)

# set definitions
target_compile_definitions(${PROJECT_NAME}
  PRIVATE $<$<CONFIG:Release>:-DNDEBUG>
)

target_link_directories(${PROJECT_NAME} PUBLIC
  ${ROOT_DIR_CORE}/lib
  ${ROOT_DIR_VIEWER}/lib
)

target_link_libraries(${PROJECT_NAME} PRIVATE 
  Qt5::Core Qt5::Widgets
  KtCore
  KtdBase
  KtaCodeModel
)

message("<<============END KtdAutoCodeItf/" ${PROJECT_NAME} " ===================" )
