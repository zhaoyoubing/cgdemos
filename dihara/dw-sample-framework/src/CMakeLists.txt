cmake_minimum_required(VERSION 3.10 FATAL_ERROR)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if (ENABLE_IMGUI)
	add_definitions(-DDWSF_IMGUI)
endif()

if (USE_VULKAN)
    add_definitions(-DDWSF_VULKAN)
	add_definitions(-DVK_NO_PROTOTYPES)	
	add_definitions(-DIMGUI_IMPL_VULKAN_USE_VOLK)
endif()

set (CMAKE_CXX_STANDARD 17)

set(DWSFW_SOURCE ${PROJECT_SOURCE_DIR}/src/timer.cpp
			     ${PROJECT_SOURCE_DIR}/src/logger.cpp
				 ${PROJECT_SOURCE_DIR}/src/utility.cpp
				 ${PROJECT_SOURCE_DIR}/src/debug_draw.cpp
				 ${PROJECT_SOURCE_DIR}/src/camera.cpp
				 ${PROJECT_SOURCE_DIR}/src/mesh.cpp
				 ${PROJECT_SOURCE_DIR}/src/material.cpp
				 ${PROJECT_SOURCE_DIR}/src/application.cpp
				 ${PROJECT_SOURCE_DIR}/src/profiler.cpp
				 ${PROJECT_SOURCE_DIR}/src/demo_player.cpp
				 ${PROJECT_SOURCE_DIR}/src/aftermath_callbacks.cpp
				 #${PROJECT_SOURCE_DIR}/extras/brdf_preintegrate_lut.cpp
				 #${PROJECT_SOURCE_DIR}/extras/cubemap_prefilter.cpp
				 #${PROJECT_SOURCE_DIR}/extras/cubemap_sh_projection.cpp
				 #${PROJECT_SOURCE_DIR}/extras/equirectangular_to_cubemap.cpp
				 ${PROJECT_SOURCE_DIR}/extras/hosek_wilkie_sky_model.cpp
				 ${PROJECT_SOURCE_DIR}/extras/ray_traced_scene.cpp
				 ${PROJECT_SOURCE_DIR}/extras/shadow_map.cpp
				 )

set(DWSFW_HEADERS ${PROJECT_SOURCE_DIR}/include/macros.h
				  ${PROJECT_SOURCE_DIR}/include/imgui_helpers.h
				  ${PROJECT_SOURCE_DIR}/include/mesh.h
				  ${PROJECT_SOURCE_DIR}/include/debug_draw.h
				  ${PROJECT_SOURCE_DIR}/include/geometry.h
				  ${PROJECT_SOURCE_DIR}/include/material.h
				  ${PROJECT_SOURCE_DIR}/include/camera.h
				  ${PROJECT_SOURCE_DIR}/include/timer.h
				  ${PROJECT_SOURCE_DIR}/include/application.h
				  ${PROJECT_SOURCE_DIR}/include/logger.h
				  ${PROJECT_SOURCE_DIR}/include/utility.h
				  ${PROJECT_SOURCE_DIR}/include/profiler.h
				  ${PROJECT_SOURCE_DIR}/include/demo_player.h
				  #${PROJECT_SOURCE_DIR}/extras/brdf_preintegrate_lut.h
				  #${PROJECT_SOURCE_DIR}/extras/cubemap_prefilter.h
				  #${PROJECT_SOURCE_DIR}/extras/cubemap_sh_projection.h
				  #${PROJECT_SOURCE_DIR}/extras/equirectangular_to_cubemap.h
				  ${PROJECT_SOURCE_DIR}/extras/hosek_wilkie_sky_model.h
				  ${PROJECT_SOURCE_DIR}/extras/ray_traced_scene.h
				  ${PROJECT_SOURCE_DIR}/extras/shadow_map.h
				  )

if (USE_VULKAN)
	list(APPEND DWSFW_HEADERS ${PROJECT_SOURCE_DIR}/include/vk.h ${PROJECT_SOURCE_DIR}/include/extensions_vk.h ${PROJECT_SOURCE_DIR}/external/imgui/backends/imgui_impl_vulkan.h)
	list(APPEND DWSFW_SOURCE ${PROJECT_SOURCE_DIR}/src/vk.cpp ${PROJECT_SOURCE_DIR}/src/extensions_vk.cpp ${PROJECT_SOURCE_DIR}/external/imgui/backends/imgui_impl_vulkan.cpp)
else()
	list(APPEND DWSFW_HEADERS ${PROJECT_SOURCE_DIR}/include/ogl.h)
	list(APPEND DWSFW_SOURCE ${PROJECT_SOURCE_DIR}/src/ogl.cpp)

endif()

if (BUILD_SHARED_LIBRARY)
	add_library(dwSampleFramework SHARED ${DWSFW_HEADERS} ${DWSFW_SOURCE})
else()
	add_library(dwSampleFramework ${DWSFW_HEADERS} ${DWSFW_SOURCE})				
endif()

target_link_libraries(dwSampleFramework assimp glad glm imgui stb_image)

if(EMSCRIPTEN)
	set_target_properties(dwSampleFramework PROPERTIES LINK_FLAGS "-O3 -s WASM=1 -s ALLOW_MEMORY_GROWTH=1 -s USE_GLFW=3 -s USE_WEBGL2=1")
else()
	target_link_libraries(dwSampleFramework glfw)

	if (USE_VULKAN)
		target_link_libraries(dwSampleFramework volk)
		target_link_libraries(dwSampleFramework ${PROJECT_SOURCE_DIR}/external/nsight-aftermath-sdk/lib/GFSDK_Aftermath_Lib.x64.lib)
	else()
		target_link_libraries(dwSampleFramework ${OPENGL_LIBRARIES})
	endif()
endif()

set(NSIGHT_AFTERMATH_DLL ${PROJECT_SOURCE_DIR}/external/nsight-aftermath-sdk/bin/GFSDK_Aftermath_Lib.x64.dll)

set(DLL_COPY_DIR ${CMAKE_SOURCE_DIR}/bin/$(Configuration))

add_custom_command(
	TARGET dwSampleFramework POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${NSIGHT_AFTERMATH_DLL}" "${DLL_COPY_DIR}"
    COMMENT "Copying GFSDK_Aftermath_Lib.x64.dll to output directory"
)