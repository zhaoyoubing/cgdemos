cmake_minimum_required(VERSION 3.15)

# Define the project/target name in one place here
set(PROJ_NAME OpenGL-Landscape)

project(${PROJ_NAME} LANGUAGES CXX)

file(GLOB_RECURSE APP_SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cc"
)

# 1. Define the executable target and its source files
add_executable(${PROJ_NAME})

# 2. source
target_sources(${PROJ_NAME}
    PRIVATE
        ${APP_SOURCES}
    )

# 3. local include
target_include_directories(${PROJ_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# 4. third-party libraries
target_link_libraries(${PROJ_NAME} PRIVATE
    libglew_static
    glfw
    glm
    stb_image
    #spdlog::spdlog
)

# copy shaders and models to the target directory
add_custom_command(
        TARGET ${PROJ_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/textures"
                $<TARGET_FILE_DIR:${PROJ_NAME}>/textures
        COMMAND ${CMAKE_COMMAND} -E copy_directory
	    "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
               $<TARGET_FILE_DIR:${PROJ_NAME}>/shaders
        )