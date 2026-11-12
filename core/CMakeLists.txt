add_library(pf_core
        src/IFilter.cpp
        src/BlurFilter.cpp
        src/BoxBlurFilter.cpp
        src/BrightnessFilter.cpp
        src/CannyFilter.cpp
        src/GrayscaleFilter.cpp
        src/InvertFilter.cpp
        src/Pipeline.cpp
        include/photonflow/FilterFactory.hpp
        src/FilterFactory.cpp
        src/FilterFactory.cpp
)

target_include_directories(pf_core
        PUBLIC include ${OpenCV_INCLUDE_DIRS})
target_link_libraries(pf_core PUBLIC ${OpenCV_LIBS})
target_compile_options(pf_core PRIVATE -Wall -Wextra -Wpedantic)