cmake_minimum_required(VERSION 4.0)
project(Glib CXX C ASM)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_C_STANDARD 23)

file(GLOB_RECURSE SRC_FILES "src/*.cpp" "src/*.c" "src/*.s")

add_library(Glib SHARED ${SRC_FILES}
        src/Graphics/Vulkan/Vulkan.h)

add_executable(vge main.cpp)

target_link_libraries(vge Glib)
