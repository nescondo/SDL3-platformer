find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(SDL3_mixer REQUIRED)
find_package(glm REQUIRED)

add_executable (SDL3-platformer "SDL3-platformer.cpp" "SDL3-platformer.h" "timer.h" "animation.h" "gameobject.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET SDL3-platformer PROPERTY CXX_STANDARD 20)
endif()

target_link_libraries(SDL3-platformer PRIVATE SDL3::SDL3 SDL3_image::SDL3_image SDL3_mixer::SDL3_mixer glm::glm)

# Copy SDL3 DLLs to executable directory after build
add_custom_command(TARGET SDL3-platformer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:SDL3-platformer>
    COMMENT "Copying SDL3.dll to output directory"
)

add_custom_command(TARGET SDL3-platformer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL3_image::SDL3_image>
        $<TARGET_FILE_DIR:SDL3-platformer>
    COMMENT "Copying SDL3_image.dll to output directory"
)