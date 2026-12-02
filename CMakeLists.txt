cmake_minimum_required(VERSION 3.14)

project(
    mfx-base-app
    LANGUAGES C
)

if( NOT DEFINED PREFIX_SYSTEM)
    set(PREFIX_SYSTEM ${CMAKE_SYSTEM_NAME})
    message(NOTICE "Using ${CMAKE_SYSTEM_NAME} as target system" )
else()
    message(NOTICE "Using ${PREFIX_SYSTEM} as target system" )
endif()

include(cmake/CPM.cmake)

set(IMPL_GLFW OFF)
set(IMPL_SDL ON)
set(IMPL_SDL3 OFF)
set(IMPL_OPENGL2 OFF)
set(IMPL_OPENGL3 ON)

if (${PREFIX_SYSTEM} STREQUAL "Windows")
set(IMGUI_FREETYPE OFF)
else()
set(IMGUI_FREETYPE ON)
endif()

set(IMPL_EXTRAS ON)
set(LUAJIT_BIN ${CMAKE_BINARY_DIR}/sdl2-imgui)

set(SDL_HIDAPI_LIBUSB ON)
set(SDL_LIBSAMPLERATE OFF)

set(MFX_BUILD_EXTRAS OFF)

CPMAddPackage(NAME LuaJIT-GL
    GITHUB_REPOSITORY sonoro1234/LuaJIT-GL
    GIT_TAG main
)

CPMAddPackage(NAME LuaJIT-SDL2
    GITHUB_REPOSITORY sonoro1234/LuaJIT-SDL2
    GIT_TAG master
)

CPMAddPackage(NAME LuaJIT-ImGui
    GITHUB_REPOSITORY sonoro1234/LuaJIT-ImGui
    GIT_TAG docking_inter
)

set(OPENSSL_OPTS )

if(${PREFIX_SYSTEM} STREQUAL "Linux")
    target_include_directories(cimgui_base PUBLIC /usr/include/freetype2)
elseif(${PREFIX_SYSTEM} STREQUAL "Darwin")
    target_include_directories(cimgui_base PUBLIC /opt/homebrew/include/freetype2)
    target_include_directories(cimgui_sdl PUBLIC /opt/homebrew/include/freetype2)
    target_link_directories(cimgui_base PUBLIC /opt/homebrew/lib)
    target_link_directories(cimgui_sdl PUBLIC /opt/homebrew/lib)
    set(OPENSSL_OPTS OPENSSL_DIR="/opt/homebrew/")
endif()

set(LUAROCKS prefix/bin/luarocks)
if (${PREFIX_SYSTEM} STREQUAL "Windows")
    add_custom_target(hererocks ALL
        COMMAND python ${CMAKE_SOURCE_DIR}/hererocks.py prefix --target vs -j @v2.1 -rlatest --verbose
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )
    set(LUAROCKS prefix/bin/luarocks.bat)
    set(OPENSSL_OPTS OPENSSL_DIR="C:/Program Files/OpenSSL")
else()
    add_custom_target(hererocks ALL
        COMMAND python ${CMAKE_SOURCE_DIR}/hererocks.py prefix -j @v2.1 -rlatest --verbose
        COMMAND prefix/bin/luarocks install luaposix
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )
endif()

IF(NOT ${PREFIX_SYSTEM} STREQUAL "Windows")
    add_custom_target(luarocks_modules ALL
        COMMAND ${LUAROCKS} install inspect
        COMMAND ${LUAROCKS} install luasocket
        COMMAND ${LUAROCKS} install rxi-json-lua
        COMMAND ${LUAROCKS} install penlight
        COMMAND ${LUAROCKS} install lua-path
        COMMAND ${LUAROCKS} install lpeg
        COMMAND ${LUAROCKS} install lua-llthreads2
        COMMAND ${LUAROCKS} install ldoc
        COMMAND ${LUAROCKS} install etlua
        COMMAND ${LUAROCKS} install luasec ${OPENSSL_OPTS}
        COMMAND ${LUAROCKS} install fun
        COMMAND ${LUAROCKS} install markdown
        COMMAND ${LUAROCKS} install argparse
        COMMAND ${LUAROCKS} install environ
        COMMAND ${LUAROCKS} install middleclass
        COMMAND ${LUAROCKS} install lua-log
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    )
endif()

if(${PREFIX_SYSTEM} STREQUAL "Linux")
    set(APP_FILE "app.sh")
elseif(${PREFIX_SYSTEM} STREQUAL "Windows")
    set(APP_FILE "app.bat")
elseif(${PREFIX_SYSTEM} STREQUAL "Darwin")
    set(APP_FILE "app.command")
endif()

add_custom_target(add_app ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/app ${CMAKE_BINARY_DIR}/prefix/app
    COMMAND ${CMAKE_COMMAND} -E remove ${CMAKE_BINARY_DIR}/prefix/hererocks.manifest
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

IF(NOT ${PREFIX_SYSTEM} STREQUAL "Windows")
    add_dependencies(luarocks_modules hererocks)
endif()
add_dependencies(add_app cimgui_sdl)
add_dependencies(add_app hererocks)

set(CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS_SKIP TRUE)
include (InstallRequiredSystemLibraries)
INSTALL(TARGETS cimgui_sdl SDL2 DESTINATION bin)
INSTALL(FILES ${LuaJIT-GL_SOURCE_DIR}/gl.lua ${LuaJIT-SDL2_SOURCE_DIR}/sdl2_ffi.lua ${LuaJIT-SDL2_SOURCE_DIR}/sdlAudioPlayer.lua DESTINATION share/lua/5.1)
INSTALL(DIRECTORY ${CMAKE_BINARY_DIR}/prefix/ DESTINATION .)
INSTALL(DIRECTORY ${LuaJIT-ImGui_SOURCE_DIR}/lua/imgui DESTINATION share/lua/5.1/)
INSTALL(FILES ${CMAKE_SOURCE_DIR}/${APP_FILE}
        PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ
        DESTINATION .)
if(UNIX)
    install(FILES ${CMAKE_BINARY_DIR}/prefix/bin/lua
        PERMISSIONS OWNER_EXECUTE OWNER_WRITE OWNER_READ
        DESTINATION bin)
endif(UNIX)

if (${MFX_BUILD_EXTRAS})
    add_library(mfx_extras SHARED extras/mfx_extras.c)
    target_include_directories(mfx_extras PRIVATE "${LuaJIT-ImGui_SOURCE_DIR}/cimgui")
    target_link_libraries(mfx_extras PRIVATE
        cimgui_sdl SDL2
    )
    add_dependencies(mfx_extras cimgui_sdl)
    INSTALL(TARGETS mfx_extras DESTINATION bin)
endif(${MFX_BUILD_EXTRAS})