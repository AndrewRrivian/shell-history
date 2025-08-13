cmake_minimum_required(VERSION 3.31)

project(itahis VERSION 0.0.1)
string(TIMESTAMP COMPILE_TIME %Y%m%d%H%M%S)
configure_file(config.h.in config.h)

list(APPEND EXTRA_INCLUDE ${HOME}/../usr/include)
list(APPEND EXTRA_LIBRARY ${HOME}/../usr/lib)

add_executable(itahis  main.cc)

target_include_directories(${PROJECT_NAME} PUBLIC
    ${PROJECT_BINARY_DIR})

target_link_libraries(${PROJECT_NAME} PUBLIC
        readline
        ncurses)

message (">>> top PROJECT_NAME: ${PROJECT_NAME}")
message (">>> top PROJECT_SOURCE_DIR: ${PROJECT_SOURCE_DIR}")
message (">>> top <PROJECT_NAME>_SOURCE_DIR: ${${TOP_PROJECT_NAME}_SOURCE_DIR}") 
message (">>> top PROJECT_BINARY_DIR: ${PROJECT_BINARY_DIR}")
message (">>> top <PROJECT_NAME>_BINARY_DIR: ${${TOP_PROJECT_NAME}_BINARY_DIR}")
message (">>> top CMAKE_PROJECT_NAME: ${CMAKE_PROJECT_NAME}")

