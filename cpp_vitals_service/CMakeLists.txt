cmake_minimum_required(VERSION 3.27.0)
project(SmartVitalsSender CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(SmartSpectra REQUIRED)
find_package(OpenCV REQUIRED)
find_package(CURL REQUIRED)

# Create executable
add_executable(smart_vitals_sender main.cpp)

# Link libraries
target_link_libraries(smart_vitals_sender
    SmartSpectra::Container
    SmartSpectra::Gui
    ${OpenCV_LIBS}
    ${CURL_LIBRARIES}
)
