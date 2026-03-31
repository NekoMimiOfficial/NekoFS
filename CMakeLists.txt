cmake_minimum_required(VERSION 3.10)
project(NekoFS VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)
find_package(CURL REQUIRED)

pkg_check_modules(FUSE REQUIRED fuse3)

include_directories(include)

file(GLOB_RECURSE SRC CONFIGURE_DEPENDS
    src/*.cpp
    modules/*.cpp
)

add_executable(${PROJECT_NAME} ${SRC})

target_include_directories(${PROJECT_NAME} PRIVATE ${FUSE_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${FUSE_LIBRARIES} CURL::libcurl)

target_compile_definitions(${PROJECT_NAME} PRIVATE FUSE_USE_VERSION=31)
