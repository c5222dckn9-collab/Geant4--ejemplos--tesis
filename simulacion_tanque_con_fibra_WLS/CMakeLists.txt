cmake_minimum_required(VERSION 3.16...3.27)
project(tesis_tanque_wls)

find_package(Geant4 REQUIRED ui_all vis_all)
include(${Geant4_USE_FILE})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include ${Geant4_INCLUDE_DIRS})

file(GLOB sources ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc ${CMAKE_CURRENT_SOURCE_DIR}/main.cc)
file(GLOB headers ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hh)

add_executable(sim_tanque ${sources} ${headers})
target_link_libraries(sim_tanque ${Geant4_LIBRARIES})

configure_file(vis.mac ${CMAKE_CURRENT_BINARY_DIR}/vis.mac COPYONLY)
