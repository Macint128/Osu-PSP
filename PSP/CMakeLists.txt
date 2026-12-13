cmake_minimum_required(VERSION 3.20)

# Use PSPDEV's psp-cmake wrapper. This project is intentionally independent
# of the .NET osu!lazer build and uses the PSPSDK native toolchain.
project(osu_lazer_psp C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include_directories(include)

add_executable(osu-lazer-psp
    src/main.c
    src/game.c
    src/input.c
    src/renderer.c
    src/timing.c
    src/beatmap.c
    src/osu_parser.c
    src/osz_loader.c
    src/mania_ruleset.c
    src/basic_mode.c
    src/catch_mode.c
    src/audio.c
    src/config.c
)
