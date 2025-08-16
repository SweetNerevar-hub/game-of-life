list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(FindGLFW)

add_library(gmbp EXCLUDE_FROM_ALL STATIC
    "${CMAKE_SOURCE_DIR}/externals/src/gmbp/Map.cpp"
    "${CMAKE_SOURCE_DIR}/externals/src/gmbp/VertexArray.cpp"
)

target_include_directories(gmbp PRIVATE ${EXT_INCLUDE_PATH})