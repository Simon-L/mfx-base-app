cmake_minimum_required(VERSION 3.14)

project(
    mfx_extras
    LANGUAGES C
)

add_library(mfx_extras SHARED mfx_extras.c)
target_include_directories(mfx_extras PRIVATE ${cimgui_SOURCE_DIR})
target_link_directories(mfx_extras PRIVATE ${MFX_BIN_PATH})
target_link_libraries(mfx_extras PRIVATE
    cimgui_sdl libSDL2.so
)