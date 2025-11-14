cmake_minimum_required(VERSION 3.10)

project(lessgo)

find_package(Geant4 REQUIRED ui_all vis_all)
include(${Geant4_USE_FILE})

include_directories(${PROJECT_SOURCE_DIR}/include)

file(GLOB sources ${PROJECT_SOURCE_DIR}/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/*.hh)

add_executable(lessgo lessgo.cc ${sources} ${headers})
target_link_libraries(lessgo ${Geant4_LIBRARIES})

add_custom_target(Simulation DEPENDS lessgo)