set(TARGET HalfSwordVR)
add_library(${TARGET} SHARED
    src/dllmain.cpp
    src/body_solver.cpp
    src/body_clips.cpp
    src/config.cpp
    src/controllers.cpp
    src/cpu_threads.cpp
    src/engine_rhi.cpp src/engine_slot.cpp src/engine_texture.cpp
    src/game_build.cpp
    src/input_watch.cpp
    src/log.cpp
    src/ofxr_menu.cpp
    src/stereo_device.cpp
    src/vr_present.cpp
    src/tuner.cpp
    src/wheel.cpp
    src/xr_loader.cpp)
target_include_directories(${TARGET} PRIVATE src ${CMAKE_CURRENT_SOURCE_DIR}/../third_party)
target_compile_definitions(${TARGET} PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS)
target_link_libraries(${TARGET} PUBLIC UE4SS)
# UE4SS loads Mods/<ModName>/dlls/main.dll
set_target_properties(${TARGET} PROPERTIES OUTPUT_NAME main)
