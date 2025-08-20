cmake_minimum_required(VERSION 3.28)

project(gameoflife LANGUAGES C CXX)

set(LIB_PATH "${CMAKE_SOURCE_DIR}/externals/libs")
set(EXT_INCLUDE_PATH "${CMAKE_SOURCE_DIR}/externals/includes/")

include("${CMAKE_SOURCE_DIR}/externals/CMakeLists.txt")

add_executable(gameoflife EXCLUDE_FROM_ALL
    src/Entry.cpp
    src/Scene.cpp
    src/Simulation.cpp
	src/SparseSim.cpp

    src/glad.c
)

target_include_directories(gameoflife PRIVATE "${CMAKE_SOURCE_DIR}/src" "${EXT_INCLUDE_PATH}")
target_link_libraries(gameoflife PRIVATE glfw gmbp)

if(WIN32)
	if(MSVC)
		string(REGEX MATCH "winmm.lib" MATCHED_SUBSTRING "${CMAKE_CXX_STANDARD_LIBRARIES}")
		if(NOT ${MATCHED_SUBSTRING} STREQUAL "")
			message("WinMM library already exists in cache!")
		else()
			set(CMAKE_CXX_STANDARD_LIBRARIES "${CMAKE_CXX_STANDARD_LIBRARIES} winmm.lib" CACHE STRING "Libraries linked by default with all C++ applications." FORCE)
		endif()

	else()
		string(REGEX MATCH "-lwinmm" MATCHED_SUBSTRING "${CMAKE_CXX_STANDARD_LIBRARIES}")
		if(NOT ${MATCHED_SUBSTRING} STREQUAL "")
			message("WinMM library already exists in cache!")
		else()
			set(CMAKE_CXX_STANDARD_LIBRARIES "${CMAKE_CXX_STANDARD_LIBRARIES} -lwinmm" CACHE STRING "Libraries linked by default with all C++ applications." FORCE)
		endif()
	endif()
endif()

add_custom_command(
    TARGET gameoflife
    POST_BUILD
    COMMAND ${CMAKE_COMMAND}
    -E copy_directory_if_different
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
    "$<TARGET_FILE_DIR:gameoflife>/shaders"
)