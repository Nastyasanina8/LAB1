cmake_minimum_required(VERSION 3.10)
project(MyLibrary VERSION 1.0.0 LANGUAGES CXX)

# Настройка стандарта C++
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === 1. СОЗДАНИЕ БИБЛИОТЕКИ ===
add_library(MyLibrary STATIC
    src/Polynomial.cpp
    # Если есть другие файлы, добавить сюда
)

# Публичные заголовочные файлы
target_include_directories(MyLibrary PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Настройка свойств библиотеки
set_target_properties(MyLibrary PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    PUBLIC_HEADER "include/mylib/Polynomial.h"
)

# === 2. ТЕСТОВОЕ ПРИЛОЖЕНИЕ ===
add_executable(polynomial_test tests/crossplatform_test.cpp)
target_link_libraries(polynomial_test MyLibrary)
target_include_directories(polynomial_test PRIVATE include)

# === 3. УСТАНОВКА БИБЛИОТЕКИ ===
install(TARGETS MyLibrary
    EXPORT MyLibraryTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
    PUBLIC_HEADER DESTINATION include/mylib
)

# Устанавливаем заголовки
install(DIRECTORY include/mylib
    DESTINATION include
)

# Создаем файл для find_package()
install(EXPORT MyLibraryTargets
    FILE MyLibraryConfig.cmake
    NAMESPACE MyLibrary::
    DESTINATION lib/cmake/MyLibrary
)