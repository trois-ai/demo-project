cmake_minimum_required(VERSION 3.20)

project(SecureWarningDemo LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(secure_warning_demo
    src/main.cpp
)

find_package(Threads REQUIRED)

target_compile_options(secure_warning_demo PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    -Wshadow
    -Wconversion
    -Wformat=2
    -fstack-protector-strong
    -fstack-clash-protection
    -D_FORTIFY_SOURCE=2
    -fno-common
    -fPIE
    -fwrapv
    $<$<CONFIG:Debug>:-fsanitize=address,undefined>
    $<$<CONFIG:RelWithDebInfo>:-fsanitize=address,undefined>
)

target_link_options(secure_warning_demo PRIVATE
    $<$<CONFIG:Debug>:-fsanitize=address,undefined>
    $<$<CONFIG:RelWithDebInfo>:-fsanitize=address,undefined>
)

target_link_libraries(secure_warning_demo PRIVATE Threads::Threads)
