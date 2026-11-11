add_library(pf_core
    src/IFilter.cpp
    src/BlurFilter.cpp
    src/BrightnessFilter.cpp
    src/CannyFilter.cpp
    src/Pipeline.cpp
    src/GrayscaleFilter.cpp
    include/photonflow/FIlterParameter.hpp
    src/IFilter.cpp
)

target_include_directories(pf_core
    PUBLIC include ${OpenCV_INCLUDE_DIRS})
target_link_libraries(pf_core PUBLIC ${OpenCV_LIBS})
target_compile_options(pf_core PRIVATE -Wall -Wextra -Wpedantic)