cmake_minimum_required(VERSION 3.16)
project(TerrariumMonitor LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(TerrariumMonitor
    main.cpp
    mainwindow.h
    mainwindow.cpp
    measurements.h
    terrarium.h
)
target_compile_features(TerrariumMonitor PRIVATE cxx_std_17)
target_link_libraries(TerrariumMonitor PRIVATE Qt6::Widgets)
