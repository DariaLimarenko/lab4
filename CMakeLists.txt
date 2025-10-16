cmake_minimum_required(VERSION 3.10)

# Название проекта
project(Lab4_NumericalMethods)

# Установка стандарта C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включение директорий с заголовочными файлами
include_directories(include)

# Добавление исполняемого файла из src/main.cpp
add_executable(lab4 src/main.cpp)

# Настройки для компилятора
if(MSVC)
    target_compile_options(lab4 PRIVATE /W4)
else()
    target_compile_options(lab4 PRIVATE -Wall -Wextra -pedantic)
endif()

# Включение математической библиотеки
if(UNIX)
    target_link_libraries(lab4 m)
endif()

# Настройки для Windows
if(WIN32)
    target_compile_definitions(lab4 PRIVATE _USE_MATH_DEFINES)
endif()

# Создание папки для результатов при сборке
add_custom_command(TARGET lab4 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/results
    COMMENT "Creating results directory"
)
