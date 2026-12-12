# Self-test for the mod's OpenXR loader and its API layer chain (stand-in runtime and layers; no
# headset, SteamVR or registry needed). Run: xr_layer_test.exe <folder with the built dlls>
set(XRLT_INCLUDES ${CMAKE_SOURCE_DIR}/mod/HalfSwordVR/src ${CMAKE_SOURCE_DIR}/mod/third_party)

add_library(xrlt_fake_runtime SHARED fake_runtime.cpp)
target_include_directories(xrlt_fake_runtime PRIVATE ${XRLT_INCLUDES})
set_target_properties(xrlt_fake_runtime PROPERTIES OUTPUT_NAME fake_runtime)

foreach(L a b c)
  add_library(xrlt_layer_${L} SHARED fake_layer.cpp)
  target_include_directories(xrlt_layer_${L} PRIVATE ${XRLT_INCLUDES})
  target_compile_definitions(xrlt_layer_${L} PRIVATE LAYER_NAME="XR_APILAYER_test_${L}" _CRT_SECURE_NO_WARNINGS)
  set_target_properties(xrlt_layer_${L} PROPERTIES OUTPUT_NAME layer_${L})
endforeach()
add_library(xrlt_layer_f SHARED fake_layer.cpp)
target_include_directories(xrlt_layer_f PRIVATE ${XRLT_INCLUDES})
target_compile_definitions(xrlt_layer_f PRIVATE LAYER_NAME="XR_APILAYER_test_f" LAYER_FAILS_AFTER_CREATE _CRT_SECURE_NO_WARNINGS)
set_target_properties(xrlt_layer_f PROPERTIES OUTPUT_NAME layer_f)
target_compile_definitions(xrlt_fake_runtime PRIVATE _CRT_SECURE_NO_WARNINGS)

add_executable(xr_layer_test xr_layer_test.cpp ${CMAKE_SOURCE_DIR}/mod/HalfSwordVR/src/xr_loader.cpp)
target_include_directories(xr_layer_test PRIVATE ${XRLT_INCLUDES})
target_compile_definitions(xr_layer_test PRIVATE NOMINMAX _CRT_SECURE_NO_WARNINGS)
target_link_libraries(xr_layer_test PRIVATE advapi32)
add_dependencies(xr_layer_test xrlt_fake_runtime xrlt_layer_a xrlt_layer_b xrlt_layer_c xrlt_layer_f)
