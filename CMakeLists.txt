cmake_minimum_required (VERSION 3.5)
project(KtdAutoCodeWsp VERSION 1.0.0)
message(">>============START " ${PROJECT_NAME} " ===================" )

# check env
IF (NOT DEFINED ENV{ROOT_DIR})
    message(FATAL_ERROR "NOT DEFINED ENVIROMENT VARIABLE: ROOT_DIR")
ELSEIF (NOT (WIN32)) #  must be windows 
    message(FATAL_ERROR "This app is only for win32!")
ELSEIF (NOT CMAKE_CL_64) # not 64bit
  message(FATAL_ERROR "不支持32位编译")
endif() 

MESSAGE(STATUS "current operation system is ${CMAKE_SYSTEM}")
message(STATUS "current operation system name is ${CMAKE_SYSTEM_NAME}")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

if(WIN32)
#源字符集指的是cpp文件中字符串的编码方式
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/source-charset:utf-8>")

#执行字符集指的是exe文件中字符串的编码方式
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/execution-charset:utf-8>")
 
endif()

# main variable
set(ROOT_DIR_CORE $ENV{ROOT_DIR}/kt/core)
set(ROOT_DIR_VIEWER $ENV{ROOT_DIR}/kt/viewer)
set(ROOT_DIR_3rdParty $ENV{ROOT_DIR}/3rdParty)

# set default for CMAKE_BUILD_TYPE
if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# Debug or Release
if (CMAKE_BUILD_TYPE MATCHES Debug) # debug
  set(KT_DIR_BIN ${ROOT_DIR_VIEWER}/debug)
  set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_DEBUG ${ROOT_DIR_VIEWER}/lib)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${KT_DIR_BIN})
else ()
  set(KT_DIR_BIN ${ROOT_DIR_VIEWER}/bin)
  set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_RELEASE ${ROOT_DIR_VIEWER}/lib)
  set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${KT_DIR_BIN})
endif ()
 
# dll and lib
set(CMAKE_BINARY_DIR ${KT_DIR_BIN})
set(LIBRARY_OUTPUT_PATH ${ROOT_DIR_VIEWER}/lib) 
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${ROOT_DIR_VIEWER}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${KT_DIR_BIN})
set(EXECUTABLE_OUTPUT_PATH "${KT_DIR_BIN}")

message(STATUS "CMAKE_BUILD_TYPE = " ${CMAKE_BUILD_TYPE})

# lib 
add_subdirectory (KtdAutoCodeItf)
add_subdirectory (KtdAutoCodeUI) 

# exe 
add_subdirectory (KtAutoCode)
 
message("<<============END " ${PROJECT_NAME} " ===================" )
