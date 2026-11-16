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
find_package(Qt6 REQUIRED COMPONENTS Widgets Concurrent)

option(PF_BUILD_TESTS "Build the unit tests" ON)
if(PF_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(core)
add_subdirectory(app)

option(PF_BUILD_GUI "Build the Qt GUI" ON)
if(PF_BUILD_GUI)
    add_subdirectory(gui)
endif()

if(PF_BUILD_TESTS)
    add_subdirectory(tests)
endif()

target_link_libraries(pf_gui PRIVATE pf_core Qt6::Widgets Qt6::Concurrent)
