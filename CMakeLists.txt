cmake_minimum_required(VERSION 3.10)

project(BFS_01_TAD C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(bfs_01
    main.c
    Implementacao_Grafo.c
    Intercafe_Grafo.h
    Implementacao_Deque.c
    Interface_Deque.h
)

if(MSVC)
    target_compile_options(bfs_01 PRIVATE /W4)
else()
    target_compile_options(bfs_01 PRIVATE -Wall -Wextra -pedantic)
endif()