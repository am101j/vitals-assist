cmake_minimum_required(VERSION 3.27.0)
project(SmartSpectraService CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SmartSpectra REQUIRED)
find_package(OpenCV REQUIRED)
find_package(nlohmann_json 3.2.0 REQUIRED)

include_directories(include)

add_executable(vitals_service vitals_service.cpp)

target_link_libraries(vitals_service
    SmartSpectra::Container
    SmartSpectra::Gui
    ${OpenCV_LIBS}
    nlohmann_json::nlohmann_json
    pthread
)
