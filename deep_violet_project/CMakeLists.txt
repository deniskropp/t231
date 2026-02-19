cmake_minimum_required(VERSION 3.16)
project(DeepVioletWallpaper)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Quick Gui)
find_package(PkgConfig REQUIRED)
pkg_check_modules(PW REQUIRED libpipewire-0.3)
pkg_check_modules(KISSFFT REQUIRED kissfft-float)

include_directories(
    ${PW_INCLUDE_DIRS}
    ${KISSFFT_INCLUDE_DIRS}
)

add_library(deepviolet_extension SHARED 
    src/main.cpp 
    src/deep_violet_renderer.cpp 
    src/AudioAnalyzer.cpp 
    src/AudioStream.cpp
    resources.qrc
)
target_link_libraries(deepviolet_extension PRIVATE Qt5::Core Qt5::Quick Qt5::Gui ${PW_LIBRARIES} ${KISSFFT_LIBRARIES} m)

add_executable(deepviolet_demo 
    src/demo_main.cpp 
    src/deep_violet_renderer.cpp 
    src/AudioAnalyzer.cpp 
    src/AudioStream.cpp
    resources.qrc
)
target_link_libraries(deepviolet_demo PRIVATE Qt5::Core Qt5::Quick Qt5::Gui ${PW_LIBRARIES} ${KISSFFT_LIBRARIES} m)
