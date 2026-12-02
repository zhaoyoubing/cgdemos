cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

# Define the project/target name in one place here
set(PROJ_NAME volumetric-fog)

project(${PROJ_NAME} LANGUAGES CXX)

file(GLOB_RECURSE APP_SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

# 1. Define the executable target and its source files
add_executable(${PROJ_NAME})

# 2. source
target_sources(${PROJ_NAME}
    PRIVATE
        ${APP_SOURCES}
    )

include_directories("${DW_SAMPLE_FRAMEWORK_INCLUDES}")

# 3. third-party libraries
target_link_libraries(${PROJ_NAME} PRIVATE
    glfw
    glad
    glm
	imgui
	dwSampleFramework
)

# copy shaders and models to the target directory
add_custom_command(
        TARGET ${PROJ_NAME} POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/data/meshes"
                $<TARGET_FILE_DIR:${PROJ_NAME}>/meshes
		
		COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/data/textures"
                $<TARGET_FILE_DIR:${PROJ_NAME}>/textures

        COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/src/shaders"
                $<TARGET_FILE_DIR:${PROJ_NAME}>/shaders
)