cmake_minimum_required(VERSION 3.14)
project(task4_ctest CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# Настройки компилятора (предупреждения как ошибки)
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -pedantic -Werror -g)
endif()

# Включаем поддержку CTest
enable_testing()

# Создаём статическую библиотеку с логикой задачи
# Это позволяет переиспользовать код во всех тестах
add_library(task4_logic STATIC
    src/logic.cpp
)

# Добавляем папку include для поиска заголовков
target_include_directories(task4_logic PRIVATE include)

# Тест 1
add_executable(test_basic tests/test_basic.cpp)
target_link_libraries(test_basic task4_logic)           # Линкуем библиотеку
target_include_directories(test_basic PRIVATE include) # Путь к заголовкам
add_test(NAME test_basic COMMAND test_basic)           # Регистрируем тест

# ТЕСТ 2
add_executable(test_circular tests/test_circular.cpp)
target_link_libraries(test_circular task4_logic)
target_include_directories(test_circular PRIVATE include)
add_test(NAME test_circular COMMAND test_circular)

# ТЕСТ 3
add_executable(test_multiple tests/test_multiple.cpp)
target_link_libraries(test_multiple task4_logic)
target_include_directories(test_multiple PRIVATE include)
add_test(NAME test_multiple COMMAND test_multiple)