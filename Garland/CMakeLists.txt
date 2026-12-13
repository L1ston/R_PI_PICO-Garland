cmake_minimum_required(VERSION 3.13)

# Pull in the Pico SDK. pico_sdk_import.cmake must be included before project().
include(pico_sdk_import.cmake)

project(garland C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(garland
    garland.c
)

target_link_libraries(garland pico_stdlib)

pico_set_program_name(garland "garland")
pico_set_program_description(garland "Raspberry Pi Pico garland controller")
pico_set_program_version(garland "1.0")

pico_add_extra_outputs(garland)
