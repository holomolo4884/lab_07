cmake_minimum_required(VERSION 3.14)
project(tasks_gtest CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -pedantic -Werror -g)
endif()

# Подключаем Google Test
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Добавляем обе задачи
add_executable(tests
    src/logic_task2.cpp
    src/logic_task3.cpp
    src/logic_task5.cpp
    src/logic_task6.cpp
    src/logic_task7.cpp
    src/logic_task8.cpp
    test/tests.cpp
)

# Путь к заголовкам
target_include_directories(tests PRIVATE include)

# Линкуем с Google Test
target_link_libraries(tests PRIVATE gtest gtest_main)