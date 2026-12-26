
cmake_minimum_required(VERSION 3.20)

project(MeteorTrack VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV REQUIRED COMPONENTS
    core
    imgproc
    imgcodecs
    videoio
    geometry
)
find_package(Boost CONFIG REQUIRED)

add_executable(MeteorTrack
    src/main.cpp
    src/VideoReader.cpp
    src/MotionDetector.cpp
    src/CandidateDetector.cpp
    src/MeteorAnalyzer.cpp
    src/MeteorTracker.cpp
    src/VideoExporter.cpp
    src/CsvExporter.cpp
)

target_include_directories(MeteorTrack PRIVATE
    include
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(MeteorTrack PRIVATE
    ${OpenCV_LIBS}
    Boost::headers
)
