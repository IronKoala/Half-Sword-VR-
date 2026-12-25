# Test of the controllers' way into OFXR-Bridge's menu (mod/HalfSwordVR/src/ofxr_menu.cpp): the mod's own controllers.cpp and
# ofxr_menu.cpp against a stand-in OpenXR runtime and OFXR's REAL menu input code. No headset, game or SteamVR; its window
# lives on a private desktop, so nothing shows on screen, takes the keyboard or moves the mouse.
#   git clone --branch v0.5.0 https://github.com/tig3rmast3r/OFXR-Bridge <src>      (GPL-3.0: kept out of this repository)
#   cmake -S tools/ofxr_menu_test -B build-ofxrtest -G "Visual Studio 17 2022" -A x64 -DOFXR_SRC=<src>
#   cmake --build build-ofxrtest --config Release
#   build-ofxrtest\Release\ofxr_menu_test.exe          (--real: only asks the installed runtime whether it takes the bindings)
cmake_minimum_required(VERSION 3.24)
project(ofxr_menu_test LANGUAGES CXX C)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(OFXR_SRC "" CACHE PATH "OFXR-Bridge source, the version the mod ships")
if(NOT EXISTS "${OFXR_SRC}/src/ui/overlay_menu_input.cpp")
  message(FATAL_ERROR "Set OFXR_SRC to an OFXR-Bridge checkout")
endif()
include(FetchContent)
set(SAFETYHOOK_FETCH_ZYDIS ON CACHE BOOL "" FORCE)
FetchContent_Declare(ofxr_safetyhook GIT_REPOSITORY https://github.com/cursey/safetyhook.git
  GIT_TAG 8cad1a1d545dadfe2944377c35c9d3cb6218c9e2)
FetchContent_MakeAvailable(ofxr_safetyhook)

set(MOD ${CMAKE_CURRENT_SOURCE_DIR}/../../mod)
add_executable(ofxr_menu_test main.cpp
  ${MOD}/HalfSwordVR/src/ofxr_menu.cpp ${MOD}/HalfSwordVR/src/controllers.cpp ${MOD}/HalfSwordVR/src/xr_loader.cpp
  ${OFXR_SRC}/src/ui/overlay_menu_input.cpp
  ${OFXR_SRC}/src/ui/vendor/imgui/imgui.cpp ${OFXR_SRC}/src/ui/vendor/imgui/imgui_draw.cpp
  ${OFXR_SRC}/src/ui/vendor/imgui/imgui_tables.cpp ${OFXR_SRC}/src/ui/vendor/imgui/imgui_widgets.cpp)
target_include_directories(ofxr_menu_test PRIVATE ${MOD}/HalfSwordVR/src ${MOD}/third_party ${OFXR_SRC}/include ${OFXR_SRC}/src/ui
  ${OFXR_SRC}/src/ui/vendor/imgui)
# The calls that would touch the real desktop go to main.cpp's stand-ins.
target_compile_definitions(ofxr_menu_test PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS
  SendInput=test_SendInput GetForegroundWindow=test_GetForegroundWindow SetForegroundWindow=test_SetForegroundWindow
  ClipCursor=test_ClipCursor GetClipCursor=test_GetClipCursor SetCapture=test_SetCapture GetCapture=test_GetCapture
  ReleaseCapture=test_ReleaseCapture)
target_link_libraries(ofxr_menu_test PRIVATE safetyhook user32 gdi32 advapi32 comctl32)
set_source_files_properties(${MOD}/HalfSwordVR/src/ofxr_menu.cpp PROPERTIES COMPILE_DEFINITIONS xr_layer_loaded=test_layer_loaded)
