cmake_minimum_required(VERSION 3.20)  # 4.0 doesn’t exist, latest stable is ~3.30
project(stdmanager)

set(CMAKE_CXX_STANDARD 20)

add_executable(stdmanager
        main.cpp
        manager.cpp
        manager.h
)

# Link system SQLite3
target_link_libraries(stdmanager PRIVATE sqlite3)
