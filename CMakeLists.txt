cmake_minimum_required(VERSION 3.20)

project(project_bloom)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/main.cpp"
    "${CMAKE_SOURCE_DIR}/core/*.cpp"
)

add_executable(project_bloom ${SOURCES})

target_include_directories(project_bloom PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

find_package(SFML 2.6 COMPONENTS graphics window system audio REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

target_link_libraries(project_bloom PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    sfml-audio
    nlohmann_json::nlohmann_json
)