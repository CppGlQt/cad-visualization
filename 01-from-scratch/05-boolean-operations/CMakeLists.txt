cmake_minimum_required(VERSION 3.16)

set(PROJECT_NAME OCascade_1)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets OpenGL)

add_definitions(-DOCC_CONVERT_SIGNALS)
set(OpenCASCADE_HOME "C:/QtProjects/occd")
set(OpenCASCADE_DIR "${OpenCASCADE_HOME}/cmake")
find_package(OpenCASCADE CONFIG REQUIRED)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        body.h
        body.cpp
        widgetocascade.h
        widgetocascade.cpp
        shader.qrc
)

add_executable(${PROJECT_NAME}
    ${PROJECT_SOURCES}
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    "${OpenCASCADE_HOME}/inc"
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt5::Widgets
    Qt5::OpenGL

    TKPrim
    TKBRep
    TKTopAlgo
    TKMesh
    TKBO
)
