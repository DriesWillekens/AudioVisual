cmake_minimum_required(VERSION 3.21)
project(AudioVisual VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGLWidgets Network NetworkAuth Test)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.h)

qt_add_executable(AudioVisual main.cpp ${SOURCES})
target_include_directories(AudioVisual PRIVATE src third_party/miniaudio)
target_link_libraries(AudioVisual PRIVATE
    Qt6::Widgets Qt6::OpenGLWidgets Qt6::Network Qt6::NetworkAuth)

# Unit tests, uitvoeren met: ctest --test-dir build --output-on-failure
enable_testing()

qt_add_executable(SpectrumAnalyzerTest tests/SpectrumAnalyzerTest.cpp
    src/dsp/Fft.cpp src/dsp/SpectrumAnalyzer.cpp src/dsp/SpectrumAnalyzer.h)
target_include_directories(SpectrumAnalyzerTest PRIVATE src)
target_link_libraries(SpectrumAnalyzerTest PRIVATE Qt6::Test)
add_test(NAME SpectrumAnalyzerTest COMMAND SpectrumAnalyzerTest)

qt_add_executable(AppSettingsTest tests/AppSettingsTest.cpp src/settings/AppSettings.cpp)
target_include_directories(AppSettingsTest PRIVATE src)
target_link_libraries(AppSettingsTest PRIVATE Qt6::Test)
add_test(NAME AppSettingsTest COMMAND AppSettingsTest)

qt_add_executable(RingBufferTest tests/RingBufferTest.cpp)
target_include_directories(RingBufferTest PRIVATE src)
target_link_libraries(RingBufferTest PRIVATE Qt6::Test)
add_test(NAME RingBufferTest COMMAND RingBufferTest)

qt_add_executable(ColorTest tests/ColorTest.cpp)
target_include_directories(ColorTest PRIVATE src)
target_link_libraries(ColorTest PRIVATE Qt6::Test)
add_test(NAME ColorTest COMMAND ColorTest)
