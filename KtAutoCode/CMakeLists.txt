cmake_minimum_required(VERSION 3.5)
project(KtAutoCode LANGUAGES CXX)
message(">>============START KtdAutoCodeUI/" ${PROJECT_NAME} " ===================" )

# 设置C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# 设置Qt工具链的环境变量
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# prepare check
IF (NOT (WIN32)) # windows 
  message(FATAL_ERROR "This app is only for win32!")
ENDIF () 
if(WIN32)
#源字符集指的是cpp文件中字符串的编码方式
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/source-charset:utf-8>")

#执行字符集指的是exe文件中字符串的编码方式
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/execution-charset:utf-8>")
 
endif()

# 查找Qt库
find_package(Qt5 COMPONENTS Widgets Core REQUIRED)

#设置exe图标资源文件
IF (WIN32) # windows
    set(app_WINRC main.rc)
    set_property(SOURCE main.rc APPEND PROPERTY
        OBJECT_DEPENDS ${PROJECT_SOURCE_DIR}/logo.ico
        )
ELSE () # linux
  set(app_WINRC "")
ENDIF ()

include_directories (
  ../KtdAutoCodeUI/public
  ../KtdAutoCodeUI
  ${ROOT_DIR_CORE}/include
  ${ROOT_DIR_VIEWER}/include
  ${ROOT_DIR_3rdParty}/spdlog/include
) 

# 将项目中的源文件添加到列表中
set(PROJECT_SOURCES
  main.cpp
  ${app_WINRC}
)

# set exe
# Debug or Release
if (CMAKE_BUILD_TYPE MATCHES Debug) # debug
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})
else ()
add_executable(${PROJECT_NAME} WIN32 ${PROJECT_SOURCES})
endif ()

# link lib
target_link_libraries(${PROJECT_NAME} PRIVATE 
  Qt5::Core Qt5::Widgets
  KtCore
  KtdBase
  KtdMainUI
  KtdAutoCodeUI
)

message("<<============END KtdAutoCodeUI/" ${PROJECT_NAME} " ===================" )
