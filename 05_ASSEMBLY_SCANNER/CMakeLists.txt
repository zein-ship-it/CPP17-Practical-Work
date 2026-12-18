cmake_minimum_required(VERSION 3.20)
project(sigscan LANGUAGES C ASM_NASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fno-pie")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -no-pie")

add_executable(sigscan
    src/main.c
    src/scanner.asm
)

target_link_options(sigscan PRIVATE -no-pie)
