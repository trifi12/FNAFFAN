cmake_minimum_required(VERSION 3.16)
project(FNAF_Project VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 3 COMPONENTS Graphics Audio Window System REQUIRED)

add_executable(fnaf_horror
    src/main.cpp
    src/Game.cpp
    src/Animatronic.cpp
    src/CameraSystem.cpp
    src/PowerManager.cpp
    src/Office.cpp
    src/AudioManager.cpp
    src/Player.cpp
    src/UI.cpp
)

target_include_directories(fnaf_horror PRIVATE include)
target_link_libraries(fnaf_horror PRIVATE SFML::Graphics SFML::Audio SFML::Window SFML::System)

if(MINGW)
    target_link_options(fnaf_horror PRIVATE -mwindows)
elseif(MSVC)
    target_compile_options(fnaf_horror PRIVATE /W4)
else()
    target_compile_options(fnaf_horror PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_custom_command(TARGET fnaf_horror POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:fnaf_horror>/assets
)
