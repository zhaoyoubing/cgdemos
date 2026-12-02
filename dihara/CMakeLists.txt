cmake_minimum_required(VERSION 3.15)
project(DWApps NONE)

message("Compiling user specified subfolders under dihara/")
add_subdirectory(dw-sample-framework)
add_subdirectory(volumetric-clouds)
add_subdirectory(volumetric-fog)


