find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)

add_executable(pf_gui
        main.cpp
        MainWindow.cpp
        ImageView.cpp
        ParameterPanel.cpp
        ImageConversion.cpp
)

target_link_libraries(pf_gui PRIVATE pf_core Qt6::Widgets)
target_compile_options(pf_gui PRIVATE -Wall -Wextra -Wpedantic)