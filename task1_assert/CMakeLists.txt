cmake_minimum_required(VERSION 3.14)
project(task1_assert CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -pedantic -Werror -g)
endif()

# Создаём исполняемый файл
add_executable(task1_tests
    src/logic.cpp
    test/tests.cpp
)

# Добавляем папку с заголовочными файлами
target_include_directories(task1_tests PRIVATE include)