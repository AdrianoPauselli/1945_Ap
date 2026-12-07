cmake_minimum_required(VERSION 4.0)
project(CMakeWithLib LANGUAGES C)


#add_library(HelloLib STATIC hellolib/src/hello.c)
add_library(HelloLib SHARED hellolib/src/hello.c)
target_include_directories(HelloLib PUBLIC hellolib/include)

add_executable(HelloApp helloapp/src/main.c)
target_link_libraries(HelloApp HelloLib)
