add_executable(pf_cli main.cpp
        ../tests/PipelineTests.cpp
        ../tests/FilterTests.cpp)
target_link_libraries(pf_cli PRIVATE pf_core)
target_compile_options(pf_cli PRIVATE -Wall -Wextra -Wpedantic)