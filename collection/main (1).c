cmake_minimum_required(VERSION 4.0)
project(CMakeApp LANGUAGES C)

#add_executable(HelloApp src/main.c src/hello.c src/new.c)
file(GLOB_RECURSE SOURCES src/*.c)
add_executable(HelloApp ${SOURCES})
target_include_directories(HelloApp PRIVATE include)
target_compile_features(HelloApp PRIVATE c_std_11)
