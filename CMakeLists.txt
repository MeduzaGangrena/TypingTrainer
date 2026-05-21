cmake_minimum_required(VERSION 3.16)
project(typing_trainer2 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)

qt_standard_project_setup()

qt_add_executable(typing_trainer2
    main.cpp
    FileManager.cpp
    FileManager.h
    TextFileReader.cpp
    TextFileReader.h
)

qt_add_qml_module(typing_trainer2
    URI typing_trainer2
    VERSION 1.0
    QML_FILES
        main.qml
        TypingTrainer.qml
    RESOURCES
        locale_data.json
)

target_resources(typing_trainer2 PRIVATE qml.qrc)

target_link_libraries(typing_trainer2 PRIVATE Qt6::Quick)