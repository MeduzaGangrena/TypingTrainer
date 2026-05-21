cmake_minimum_required(VERSION 3.10)
project(TypingTrainerNormal)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Установка кодировки UTF-8 для MSVC
if(MSVC)
    add_compile_options(/utf-8)
    add_compile_options(/W3)
endif()

# Исходные файлы
set(SOURCES
    main.cpp
)

# Заголовочные файлы
set(HEADERS
    resource.h
    json_helper.h
)

# Создание исполняемого файла
if(WIN32)
    add_executable(${PROJECT_NAME} WIN32 ${SOURCES} ${HEADERS})
    
    # Линковка с библиотеками Windows
    target_link_libraries(${PROJECT_NAME} 
        user32
        gdi32
        comctl32
    )
else()
    message(FATAL_ERROR "This project is designed for Windows only")
endif()

# Установка свойств
set_target_properties(${PROJECT_NAME} PROPERTIES
    WIN32_EXECUTABLE TRUE
)
