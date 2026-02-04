# the minimum version of CMake.
cmake_minimum_required(VERSION 3.5.0)
project(zxingcpp)
set(ZXING_READERS ON)
set(ZXING_WRITERS OFF)
set(ZXING_EXPERIMENTAL_API ON CACHE BOOL "Enable ZXing experimental API (hardcoded for this wrapper)")

set(NATIVERENDER_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})

if(DEFINED PACKAGE_FIND_FILE)
    include(${PACKAGE_FIND_FILE})
endif()

include_directories(${NATIVERENDER_ROOT_PATH}
                    ${NATIVERENDER_ROOT_PATH}/include)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../../../zxing-cpp/core ZXing EXCLUDE_FROM_ALL)

add_library(zxingcpp SHARED ZXingCpp.cpp)

target_link_options(zxingcpp PRIVATE "-Wl,-z,max-page-size=16384")
target_link_libraries(zxingcpp PUBLIC ZXing::ZXing libace_napi.z.so libhilog_ndk.z.so libpixelmap.so)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_link_options(zxingcpp PUBLIC)

    # 启用链接时优化（LTO: Link Time Optimization）
    # -flto=thin: 使用"瘦"LTO模式，在链接时进一步优化
    set(LTO_FLAG "-flto=thin")

    # 添加编译选项
    # -O3: 最高级别优化
    # 注意：-march=native 不适用于交叉编译，已移除
    add_compile_options(-O3)

    # 为mqtt目标添加特定的编译选项
    # PRIVATE: 只对mqtt本身有效
    target_compile_options(zxingcpp PRIVATE ${LTO_FLAG})

    # 为mqtt目标添加链接选项
    target_link_options(zxingcpp PRIVATE ${LTO_FLAG})
endif()
