cmake_minimum_required(VERSION 3.16)

project(lab_04 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Складываем исполняемый файл в директорию сборки (build).
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    Button/Button.cpp
    Button/Button.h
    Cabin/Cabin.cpp
    Cabin/Cabin.h
    Controller/Controller.cpp
    Controller/Controller.h
    Doors/Doors.cpp
    Doors/Doors.h
    Elevator/Elevator.cpp
    Elevator/Elevator.h
    FloorQueue/FloorQueue.cpp
    FloorQueue/FloorQueue.h
    Settings/Settings.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(lab_04
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    add_executable(lab_04 ${PROJECT_SOURCES})
endif()

target_link_libraries(lab_04 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_include_directories(lab_04 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(lab_04)
endif()