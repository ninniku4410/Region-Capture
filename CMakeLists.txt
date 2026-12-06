cmake_minimum_required(VERSION 3.28)
project(obs-region-capture VERSION 1.0.0 LANGUAGES CXX)

if(NOT WIN32)
  message(FATAL_ERROR "Region Capture is currently a Windows-only plugin")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Point libobs_DIR at libobsConfig.cmake from the OBS plugin template SDK.
find_package(libobs CONFIG REQUIRED)

add_library(obs-region-capture MODULE
    src/selector.cpp
    src/region-source.cpp
)
target_compile_definitions(obs-region-capture PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
# The source contains UTF-8 Japanese UI text. Windows Japanese code page 932
# otherwise corrupts string literals and produces C2001/C4819 errors.
if(MSVC)
  target_compile_options(obs-region-capture PRIVATE /utf-8)
endif()
target_link_libraries(obs-region-capture PRIVATE OBS::libobs user32 gdi32 msimg32 gdiplus dwmapi)
set_target_properties(obs-region-capture PROPERTIES PREFIX "" OUTPUT_NAME "obs-region-capture")

install(TARGETS obs-region-capture RUNTIME DESTINATION "obs-region-capture" LIBRARY DESTINATION "obs-region-capture")

# OBS module locale files for per-user interface language.
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/data/locale/"
    DESTINATION "obs-region-capture/data/locale"
    FILES_MATCHING PATTERN "*.ini")
