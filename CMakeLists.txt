cmake_minimum_required(VERSION 3.16)
project(cs16cheat CXX)

set(CMAKE_CXX_STANDARD 17)
set(MH_ROOT "" CACHE PATH "MinHook")
set(IMGUI_ROOT "" CACHE PATH "ImGui")

file(GLOB MH_SRC "${MH_ROOT}/src/*.c")
file(GLOB IMGUI_SRC
    "${IMGUI_ROOT}/imgui.cpp"
    "${IMGUI_ROOT}/imgui_draw.cpp"
    "${IMGUI_ROOT}/imgui_tables.cpp"
    "${IMGUI_ROOT}/imgui_widgets.cpp"
    "${IMGUI_ROOT}/backends/imgui_impl_dx9.cpp"
    "${IMGUI_ROOT}/backends/imgui_impl_win32.cpp"
)

add_library(cheat SHARED
    src/dllmain.cpp
    src/hooks.cpp
    src/menu.cpp
    ${MH_SRC}
    ${IMGUI_SRC}
)

target_include_directories(cheat PRIVATE
    src
    "${MH_ROOT}/include"
    "${IMGUI_ROOT}"
    "${IMGUI_ROOT}/backends"
)
target_link_libraries(cheat PRIVATE d3d9 user32)
set_target_properties(cheat PROPERTIES OUTPUT_NAME "cheat")

add_executable(injector injector/main.cpp)
set_target_properties(injector PROPERTIES OUTPUT_NAME "injector")
