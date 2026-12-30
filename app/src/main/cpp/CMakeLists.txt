cmake_minimum_required(VERSION 3.22.1)
project(afterline LANGUAGES CXX)

add_library(afterline SHARED native_bridge.cpp engine/Engine.cpp)
target_compile_features(afterline PRIVATE cxx_std_17)
target_include_directories(afterline PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

find_library(log-lib log)
find_library(gles-lib GLESv3)
target_link_libraries(afterline ${log-lib} ${gles-lib})
