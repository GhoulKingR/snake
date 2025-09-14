cmake_minimum_required(VERSION 4.0)
project(snake)

find_package(raylib CONFIG REQUIRED)

file(GLOB Sources
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "src/*.cpp"
    "src/*.hpp"
)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/src/assets/
     DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/assets)

add_executable(${PROJECT_NAME} ${Sources})
target_link_libraries(${PROJECT_NAME} raylib)