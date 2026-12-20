cmake_minimum_required(VERSION 3.24)

set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
set(CMAKE_POLICY_VERSION_MINIMUM 3.13)
set(PROJECT_VERSION "2.0.0.0" CACHE STRING "Project version")

project(zFoods_TCoM
	DESCRIPTION "Food bonus and Jil tracker for The Chronicles of Myrtana: Archolos"
	VERSION ${PROJECT_VERSION}
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(PlatformSuffix G2A)
set(GothicNamespace Gothic_II_Addon)
set(GOTHIC_API_${PlatformSuffix} ON)
add_subdirectory(dependencies/union/union-api EXCLUDE_FROM_ALL)
add_subdirectory(dependencies/union/gothic-api)

set(IppFile Plugin.ipp)
configure_file(src/IppFileTemplate.in src/generated_ipp/Plugin_g2a.cpp @ONLY)

if("${PROJECT_VERSION_MINOR}" STREQUAL "")
	message(FATAL_ERROR "PROJECT_VERSION must include at least a major and minor number")
endif()
foreach(component PATCH TWEAK)
	if("${PROJECT_VERSION_${component}}" STREQUAL "")
		set(PROJECT_VERSION_${component} 0)
	endif()
endforeach()
set(file_version "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}.${PROJECT_VERSION_TWEAK}")
string(REPLACE "." "," version_numbers "${file_version}")
string(TIMESTAMP year "%Y")
configure_file(cmake/version.rc.in version.rc @ONLY)

add_library(${PROJECT_NAME} SHARED
	src/DllMain.cpp
	"${CMAKE_CURRENT_BINARY_DIR}/src/generated_ipp/Plugin_g2a.cpp"
	"${CMAKE_CURRENT_BINARY_DIR}/version.rc"
)
target_link_libraries(${PROJECT_NAME} PRIVATE gothic_api union_api_lib)
target_include_directories(${PROJECT_NAME} PRIVATE userapi src)
target_precompile_headers(${PROJECT_NAME} PRIVATE <Union/Hook.h> <ZenGin/zGothicAPI.h>)

if(CMAKE_HOST_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_EXPORT_COMPILE_COMMANDS)
	include(configure_msvc_wine_intellisense)
	configure_msvc_wine_intellisense(${PROJECT_NAME} "src/${IppFile}")
endif()

set(VDF_BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/vdf")
set(VDF_AUTORUN_DIR "${VDF_BUILD_DIR}/System/Autorun")
file(COPY vdf/ DESTINATION "${VDF_BUILD_DIR}" FOLLOW_SYMLINK_CHAIN)
configure_file(vdf/build.vm "${VDF_BUILD_DIR}/build.vm")

add_custom_target(build_vdf ALL
	COMMAND ${CMAKE_COMMAND} -E make_directory "${VDF_AUTORUN_DIR}"
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:${PROJECT_NAME}>" "${VDF_AUTORUN_DIR}"
	COMMAND ${CMAKE_COMMAND}
		"-DVDF_EXECUTABLE=${VDF_BUILD_DIR}/GothicVDFS.exe"
		"-DVDF_SCRIPT=${VDF_BUILD_DIR}/build.vm"
		"-DVDF_OUTPUT=${VDF_BUILD_DIR}/${PROJECT_NAME}.vdf"
		"-DVDF_WORKING_DIRECTORY=${VDF_BUILD_DIR}"
		-P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/run_gothic_vdfs.cmake"
	DEPENDS ${PROJECT_NAME}
	COMMENT "Packaging ${PROJECT_NAME}.vdf"
	VERBATIM
)
