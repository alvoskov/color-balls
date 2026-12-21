cmake_minimum_required(VERSION 3.16)

project(cballs LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ============================================================================
# The game source code
# ============================================================================
set(CBALLS_CORE_SOURCES
    engine.c
    gamedata.c
    osintf.c
    render.c
)

if(WIN32)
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

    add_executable(cballs
        ${CBALLS_CORE_SOURCES}
        bgi_nt.c
    )

    target_link_libraries(cballs PRIVATE
        openbgi
        gdi32
        user32
    )
else()
    # ========================================================================
    # Linux / WSL: SDL2_bgi + SDL2
    # ========================================================================
    find_package(SDL2 REQUIRED)

    # Собираем SDL2_bgi как отдельную статическую библиотеку,
    # чтобы предупреждения внутри неё не попадали под COMPILE_WARNING_AS_ERROR
    add_library(sdl2_bgi STATIC
        SDL2_bgi/SDL2_bgi.c
    )
    target_include_directories(sdl2_bgi PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/SDL2_bgi
        ${SDL2_INCLUDE_DIRS}
    )
    target_link_libraries(sdl2_bgi PUBLIC
        ${SDL2_LIBRARIES}
        m
    )

    add_executable(cballs
        ${CBALLS_CORE_SOURCES}
        bgi_sdl2_bgi.c
    )

    target_link_libraries(cballs PRIVATE
        sdl2_bgi
    )
endif()

# ============================================================================
# Strict compilers warning (only for the game source code)
# ============================================================================
set_target_properties(cballs PROPERTIES COMPILE_WARNING_AS_ERROR ON)
target_compile_options(cballs PRIVATE
    $<$<OR:$<C_COMPILER_ID:GNU>,$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>>:-Wall -Wextra>
    $<$<OR:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>:/W4>
    $<$<OR:$<C_COMPILER_ID:OpenWatcom>,$<CXX_COMPILER_ID:OpenWatcom>>:-wx>
)
