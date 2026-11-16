include(FetchContent)

# Downloads GoogleTest the first time CMake runs (needs internet).
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

add_executable(pf_tests
        PipelineTests.cpp
        FilterTests.cpp
)

target_link_libraries(pf_tests PRIVATE pf_core GTest::gtest_main)

# Registers every TEST(...) with ctest.
gtest_discover_tests(pf_tests)