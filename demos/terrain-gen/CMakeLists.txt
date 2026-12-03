cmake_minimum_required(VERSION 3.10)

set(PROJ_NAME terrainGen)

project(${PROJ_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_BUILD_TYPE Release)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)


#include_directories(include)

set(SOURCE_FILES
  src/window.cpp
  src/shader.cpp
  src/config.cpp
  src/exporter.cpp
  src/terrain.cpp
  src/main.cpp
)

add_executable(${PROJ_NAME} ${SOURCE_FILES})
target_link_libraries(${PROJ_NAME} glfw glm glad)

# copy shaders and models to the target directory
add_custom_command(
        TARGET ${PROJ_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/shaders"
                $<TARGET_FILE_DIR:${PROJ_NAME}>/shaders
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
		"${CMAKE_CURRENT_SOURCE_DIR}/config.txt"
                $<TARGET_FILE_DIR:${PROJ_NAME}>/config.txt
        )
