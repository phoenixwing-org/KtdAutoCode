cmake_minimum_required(VERSION 3.5)
project(KtdAutoCodeUI LANGUAGES CXX)
message(">>============START KtdAutoCodeUI/" ${PROJECT_NAME} " ===================" )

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
  ../KtdAutoCodeItf/public
  ${KT_ROOT_CORE}/include
  ${KT_ROOT_VIEWER}/include
  ${KT_ROOT_LICNESE}/include
  ${KT_3rdParty}/spdlog/include
)

# 将项目中的源文件添加到列表中
set(PROJECT_SOURCES
public/KtdAutoCodeUI.h
public/KtdAutoCodeFactory.h
KtdAutoCodeFactory.cpp
public/KtdAutoCodeView.h
KtdAutoCodeView.cpp
public/KtdAutoCodeCmd.h
KtdAutoCodeCmd.cpp 

# private
KtdAutoCodeDelegate.h
KtdAutoCodeDelegate.cpp 
KtdAutoCodePlugin.h
KtdAutoCodePlugin.cpp 
KtwActivityBar.h
KtwActivityBar.cpp 
KtdAtcFindReplacePanel.h
KtdAtcFindReplacePanel.cpp
KtwOutputPanel.h
KtwOutputPanel.cpp
KtdAtcConfigFilesPanel.h
KtdAtcConfigFilesPanel.cpp
KtdAtcTablePanel.h
KtdAtcTablePanel.cpp
KtdAtcCodePropertyPanel.h
KtdAtcCodePropertyPanel.cpp
KtdAtcPrimarySideBar.h
KtdAtcPrimarySideBar.cpp

KtdAutoCodeUI.qrc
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
  ${KT_ROOT_CORE}/lib
  ${KT_ROOT_VIEWER}/lib
  ${KT_ROOT_LICNESE}/lib
)

target_link_libraries(${PROJECT_NAME} PRIVATE 
  Qt5::Core Qt5::Widgets
  KtCore
  KtdBase
  KtdAutoCodeItf
  KtwWidgets
  KtLicense
)

message("<<============END KtdAutoCodeUI/" ${PROJECT_NAME} " ===================" )
