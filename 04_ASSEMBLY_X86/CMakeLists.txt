cmake_minimum_required(VERSION 3.20)
project(asm_lab LANGUAGES CXX ASM_NASM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# >>> Номер варианта, выданный преподавателем (1..10) <<<
set(VARIANT 1)

# Каталог с abi.inc для директивы %include
set(CMAKE_ASM_NASM_FLAGS "${CMAKE_ASM_NASM_FLAGS} -I${CMAKE_SOURCE_DIR}/common/")
# Отладочная информация для .asm (формат DWARF есть только в ELF)
if(CMAKE_ASM_NASM_OBJECT_FORMAT MATCHES "elf")
    set(CMAKE_ASM_NASM_FLAGS_DEBUG "-g -F dwarf")
endif()

# Задание 1: только C++, ассемблер читаем
add_executable(t1_disasm t1_disasm/main.cpp)

# Задания 2-5: C++ (тесты) + собственный модуль на ассемблере
function(asm_task name)
    add_executable(${name} ${ARGN})
    target_include_directories(${name} PRIVATE ${CMAKE_SOURCE_DIR}/common)
    target_compile_definitions(${name} PRIVATE VARIANT=${VARIANT})
endfunction()

asm_task(t2_first  t2_first/main.cpp  t2_first/t2.asm)
asm_task(t3_branch t3_branch/main.cpp t3_branch/t3.asm t3_branch/t3_var.asm)
asm_task(t4_memory t4_memory/main.cpp t4_memory/t4.asm t4_memory/t4_var.asm)
asm_task(t5_stack  t5_stack/main.cpp  t5_stack/t5.asm  t5_stack/t5_var.asm)
