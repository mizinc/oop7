cmake_minimum_required(VERSION 3.16)

project(dungeon_async_lab7 LANGUAGES CXX)

# Стандарт C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Исходные файлы
set(SOURCES
    main.cpp
    npc.cpp
    factory.cpp
    threads.cpp
)

set(HEADERS
    npc.h
    factory.h
    game.h
    threads.h
    visitor.h
    observer.h
)

add_executable(dungeon_async
    ${SOURCES}
    ${HEADERS}
)

# Потоки (обязательно!)
find_package(Threads REQUIRED)
target_link_libraries(dungeon_async PRIVATE Threads::Threads)

# Предупреждения компилятора (по желанию, но полезно для защиты)
if (MSVC)
    target_compile_options(dungeon_async PRIVATE /W4)
else()
    target_compile_options(dungeon_async PRIVATE -Wall -Wextra -Wpedantic)
endif()
