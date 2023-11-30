cmake_minimum_required (VERSION 3.5)
project(KtdAutoCodeWsp VERSION 1.0.0)
message(">>============START " ${PROJECT_NAME} " ===================" )

MESSAGE(STATUS "current operation system is ${CMAKE_SYSTEM}")
message(STATUS "current operation system name is ${CMAKE_SYSTEM_NAME}")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# 检查环境变量定义
IF (NOT DEFINED ENV{KT_ROOT})
    message(FATAL_ERROR "NOT DEFINED ENVIROMENT VARIABLE: KT_ROOT")
ELSEIF (NOT DEFINED ENV{KT_INCLUDES})
    message(FATAL_ERROR "NOT DEFINED ENVIROMENT VARIABLE: KT_INCLUDES")
ENDIF()

# check system: must be windows
IF (NOT (WIN32)) # windows 
    message(FATAL_ERROR "This app is only for win32!")
ENDIF () 

# 环境变量定义为变量, 注意：环境变量用反斜杠/ 否则容易解释出问题
set(KT_ROOT $ENV{KT_ROOT})
set(KT_INCLUDES $ENV{KT_INCLUDES})

# 64 or 32 platform
IF(CMAKE_CL_64)
    set(PlatformFolder x64)
ENDIF(CMAKE_CL_64)

# Debug or Release
set(CMAKE_BUILD_TYPE "Debug")

# 区分debug release
if (CMAKE_BUILD_TYPE MATCHES Debug) # debug
    set(KT_ROOT_BIN ${KT_ROOT}/debug/${PlatformFolder}) 
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_DEBUG ${KT_ROOT_BIN})
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${KT_ROOT_BIN})
else ()
    set(KT_ROOT_BIN ${KT_ROOT}/release/${PlatformFolder})
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_RELEASE ${KT_ROOT_BIN})
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${KT_ROOT_BIN})
endif ()
set(KT_ROOT_LIB ${KT_ROOT_BIN})
 
# dll and lib
set(CMAKE_BINARY_DIR ${KT_ROOT_BIN})
set(LIBRARY_OUTPUT_PATH ${KT_ROOT_BIN}) 

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(EXECUTABLE_OUTPUT_PATH "${LIBRARY_OUTPUT_PATH}")

message(STATUS "PlatformFolder   = " ${PlatformFolder})
message(STATUS "CMAKE_BUILD_TYPE = " ${CMAKE_BUILD_TYPE})

# lib 
add_subdirectory (KtdAutoCodeItf)
add_subdirectory (KtdAutoCodeUI) 

# exe 
add_subdirectory (KtdAutoCodeEntry) 

# 编译顺序 
add_dependencies(KtdAutoCodeEntry KtdAutoCodeUI)
add_dependencies(KtdAutoCodeUI KtdAutoCodeItf)

message("<<============END " ${PROJECT_NAME} " ===================" )
