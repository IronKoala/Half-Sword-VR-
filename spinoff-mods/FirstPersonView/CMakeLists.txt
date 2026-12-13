# FirstPersonView: a standalone UE4SS C++ mod for flat-screen Half Sword.
# Builds against the same pinned UE4SS as the rest of this repo (deps/RE-UE4SS), because C++ mods must
# match the UE4SS build they load into. It shares no code with the VR mod.
#   cmake -S spinoff-mods/FirstPersonView -B build-fpv -G "Visual Studio 17 2022" -A x64
#   cmake --build build-fpv --config Game__Shipping__Win64 --target FirstPersonView
cmake_minimum_required(VERSION 3.22)
project(FirstPersonViewMod LANGUAGES CXX)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../../deps/RE-UE4SS ${CMAKE_BINARY_DIR}/RE-UE4SS)

set(TARGET FirstPersonView)
add_library(${TARGET} SHARED src/dllmain.cpp)
target_include_directories(${TARGET} PRIVATE src)
target_compile_definitions(${TARGET} PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS)
target_compile_features(${TARGET} PRIVATE cxx_std_20)
target_link_libraries(${TARGET} PUBLIC UE4SS)
# UE4SS loads Mods/<ModName>/dlls/main.dll
set_target_properties(${TARGET} PROPERTIES OUTPUT_NAME main)
