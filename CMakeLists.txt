cmake_minimum_required(VERSION 3.16)

project(cballs LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ============================================================================
# OpenBGI linked as a static library
# ============================================================================

set(OPENBGI_SOURCES
    openbgi/library/bgi.c
    openbgi/library/client.c
    openbgi/library/graphics.c
    openbgi/library/ipc.c
    openbgi/library/server.c
)

add_library(openbgi STATIC ${OPENBGI_SOURCES})

target_include_directories(openbgi PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/openbgi/library
)

# ============================================================================
# Game executable file (Windows)
# ============================================================================

add_executable(cballs
    engine.c
    gamedata.c
    osintf.c
    render.c
    bgi_nt.c
)

target_link_libraries(cballs PRIVATE
    openbgi
    gdi32
    user32
)

set_target_properties(cballs PROPERTIES COMPILE_WARNING_AS_ERROR ON)
target_compile_options(cballs PRIVATE
    $<$<OR:$<C_COMPILER_ID:GNU>,$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>>:-Wall -Wextra>
    $<$<OR:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>:/W4>
    $<$<OR:$<C_COMPILER_ID:OpenWatcom>,$<CXX_COMPILER_ID:OpenWatcom>>:-wx>
)
