cmake_minimum_required(VERSION 3.16)
project(opencv_photo_editor VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(PF_SANITIZE "Enable AddressSanitizer + UBSan" OFF)
if(PF_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs)

add_subdirectory(core)
add_subdirectory(app)