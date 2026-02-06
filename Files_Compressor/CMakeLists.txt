cmake_minimum_required(VERSION 3.20)

project(file_processor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(file_processor
    main.cpp
    worker.cpp
)

target_include_directories(file_processor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
