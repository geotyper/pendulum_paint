cmake_minimum_required(VERSION 3.16)
project(pendulum_paint LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Добавили OpenGLWidgets
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    OpenGL         # для QOpenGLFunctions
    OpenGLWidgets  # для QOpenGLWidget
)

add_executable(pendulum_paint
    main.cpp
    Simulation.h
    Simulation.cpp
    GLWidget.h
    GLWidget.cpp
    MainWindow.h
    MainWindow.cpp
)

target_link_libraries(pendulum_paint PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
)
