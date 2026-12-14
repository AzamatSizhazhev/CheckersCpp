cmake_minimum_required(VERSION 3.19)
project(CppProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3.0 COMPONENTS Graphics Window System REQUIRED)
find_package(Threads REQUIRED)

include_directories(include)

add_executable(CppProject
        src/main.cpp
        src/board.cpp
        src/calculate.cpp
        src/presenter.cpp
        src/move.cpp
)

target_link_libraries(CppProject PRIVATE
        SFML::Graphics
        SFML::Window
        SFML::System
        Threads::Threads
)