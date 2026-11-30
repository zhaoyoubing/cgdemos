cmake_minimum_required(VERSION 3.15)

# Define the project/target name in one place here
set(PROJ_NAME Tree-Generator)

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

# 3. local include
target_include_directories(${PROJ_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  #${CMAKE_SOURCE_DIR}/submodules/SDL2/include 
)

# 3. local include
#target_include_directories(${PROJ_NAME} PRIVATE
#  ${CMAKE_CURRENT_SOURCE_DIR}
#)

# 4. third-party libraries
target_link_libraries(${PROJ_NAME} PRIVATE
    glfw
    glad
    glm
    SDL2::SDL2
    #spdlog::spdlog
)

# copy shaders and models to the target directory
add_custom_command(
        TARGET ${PROJ_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
		"${CMAKE_CURRENT_SOURCE_DIR}/content"
                $<TARGET_FILE_DIR:${PROJ_NAME}>/content
        #COMMAND ${CMAKE_COMMAND} -E copy_directory
	#	"${CMAKE_CURRENT_SOURCE_DIR}/Models"
        #       $<TARGET_FILE_DIR:${PROJ_NAME}>/Models
        )