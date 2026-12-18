cmake_minimum_required(VERSION 3.16)
project(cs16cheat CXX)
set(CMAKE_CXX_STANDARD 17)

add_library(cheat SHARED
    src/dllmain.cpp
    src/hooks.cpp
    src/menu.cpp
)
target_include_directories(cheat PRIVATE src)
target_link_libraries(cheat PRIVATE user32)
set_target_properties(cheat PROPERTIES OUTPUT_NAME "cheat")

add_executable(injector injector/main.cpp)
set_target_properties(injector PROPERTIES OUTPUT_NAME "injector")
