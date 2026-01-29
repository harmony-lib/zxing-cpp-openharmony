# the minimum version of CMake.
cmake_minimum_required(VERSION 3.5.0)
project(ZXingCppOpenHarmony)
set(ZXING_READERS ON)
set(ZXING_WRITERS OFF)
set(ZXING_EXPERIMENTAL_API ON CACHE BOOL "Enable ZXing experimental API (hardcoded for this wrapper)")

set(NATIVERENDER_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})

if(DEFINED PACKAGE_FIND_FILE)
    include(${PACKAGE_FIND_FILE})
endif()

include_directories(${NATIVERENDER_ROOT_PATH}
                    ${NATIVERENDER_ROOT_PATH}/include)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../../../../../core ZXing EXCLUDE_FROM_ALL)

add_library(zxingcpp_openharmony SHARED ZXingCpp.cpp)

target_link_options(zxingcpp_openharmony PRIVATE "-Wl,-z,max-page-size=16384")
target_link_libraries(zxingcpp_openharmony PUBLIC ZXing::ZXing libace_napi.z.so libhilog_ndk.z.so)
