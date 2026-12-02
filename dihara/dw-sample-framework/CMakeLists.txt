cmake_minimum_required(VERSION 3.10 FATAL_ERROR)

set(PROJ_NAME dwSampleFramework)

project(${PROJ_NAME})

# Options
set(BUILD_SAMPLES OFF CACHE BOOL "Build example projects.")
set(BUILD_SHARED_LIBRARY OFF CACHE BOOL "Build shared library.")
set(ENABLE_CLANG_FORMATTING OFF CACHE BOOL "Enable clang formatting.")
set(USE_VULKAN OFF CACHE BOOL "Use Vulkan graphics API.")
#set(ENABLE_IMGUI true CACHE BOOL "Enable ImGui.")
set(VOLK_STATIC_DEFINES "VK_USE_PLATFORM_WIN32_KHR")

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/lib")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

set(DWSFW_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/include")
set(DWSFW_EXTRAS_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/extras")
set(JSON_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/external/json/single_include/nlohmann")
#set(VMA_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/external/VulkanMemoryAllocator/include")
set(VOLK_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/external/volk")
set(NSIGHT_AFTERMATH_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/external/nsight-aftermath-sdk/include")

if (USE_VULKAN)
    find_package(Vulkan)
else()
    find_package(OpenGL REQUIRED)
endif()

set(DW_SAMPLE_FRAMEWORK_INCLUDES ${DWSFW_INCLUDE_DIRS}
                                 ${DWSFW_EXTRAS_INCLUDE_DIRS}
                                 ${JSON_INCLUDE_DIRS}
                                 #${VMA_INCLUDE_DIRS}
                                 ${VOLK_INCLUDE_DIRS}
                                 ${NSIGHT_AFTERMATH_INCLUDE_DIRS}
                                 PARENT_SCOPE)

include_directories(${DWSFW_INCLUDE_DIRS}
                    ${DWSFW_EXTRAS_INCLUDE_DIRS}
                    ${JSON_INCLUDE_DIRS}
                    #${VMA_INCLUDE_DIRS}
                    ${VOLK_INCLUDE_DIRS}
                    ${NSIGHT_AFTERMATH_INCLUDE_DIRS})
          
if (USE_VULKAN)
    add_subdirectory(external/volk)
endif()
      
add_subdirectory(src)

#add_subdirectory(src)

# not working at the moment
if (BUILD_SAMPLES)
#    add_subdirectory(sample)
endif()

if (ENABLE_CLANG_FORMATTING)
    find_program(CLANG_FORMAT_EXE NAMES "clang-format" DOC "Path to clang-format executable")

    file(GLOB_RECURSE DWSF_HEADERS ${PROJECT_SOURCE_DIR}/include/*.h)
    file(GLOB_RECURSE DWSF_SOURCES ${PROJECT_SOURCE_DIR}/src/*.cpp)

    file(GLOB_RECURSE DWSF_SAMPLE_HEADERS ${PROJECT_SOURCE_DIR}/sample/*.h)
    file(GLOB_RECURSE DWSF_SAMPLE_SOURCES ${PROJECT_SOURCE_DIR}/sample/*.cpp)

    if(CLANG_FORMAT_EXE)
        add_custom_target(clang-format-project-files COMMAND ${CLANG_FORMAT_EXE} -i -style=file ${DWSF_HEADERS} ${DWSF_SOURCES} ${DWSF_SAMPLE_HEADERS} ${DWSF_SAMPLE_SOURCES})
    endif()
endif()
