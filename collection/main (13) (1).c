add_executable(HelloApp src/main.c)
target_link_libraries(HelloApp HelloLib)

add_custom_command(
    TARGET HelloApp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:HelloLib> $<TARGET_FILE_DIR:HelloApp>
)