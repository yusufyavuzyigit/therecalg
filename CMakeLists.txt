cmake_minimum_required(VERSION 3.60)
project(RecAlg)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(Core)

add_executable(RecAlg App/main.cpp)
target_link_libraries(RecAlg PRIVATE RecAlgCore)
set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT RecAlg)