cmake_minimum_required(VERSION 3.25)
project(PonPon LANGUAGES C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(raylib STATIC IMPORTED)
set_target_properties(raylib PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/vendor/raylib-6.2_win64_mingw-w64/lib/libraylib.a"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/vendor/raylib-6.2_win64_mingw-w64/include"
)

add_executable(ponpon
    src/agari.c
    src/debug.c
    src/game.c
    src/graphutils.c
    src/main.c
    src/meld.c
    src/tileutils.c
)
set_target_properties(ponpon PROPERTIES
    C_STANDARD 23
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO
)
target_include_directories(ponpon PRIVATE include)
target_link_libraries(ponpon PRIVATE raylib winmm gdi32)

add_custom_target(run
    COMMAND "$<TARGET_FILE:ponpon>"
    DEPENDS ponpon
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    USES_TERMINAL
)
