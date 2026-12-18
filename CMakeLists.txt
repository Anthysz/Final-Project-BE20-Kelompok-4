cmake_minimum_required(VERSION 3.16)

project(FoodFestivalManagementSystem
    VERSION 1.0.0
    DESCRIPTION "Food Festival Management System - BE20 Kelompok 4"
    LANGUAGES C
)

# The project uses standard C (stdio, stdlib, string, ctype, errno, time).
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(food_festival
    main.c
)

# Enable useful compiler warnings for GCC and Clang.
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(food_festival PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# Keep runtime data files (festival.txt) in the build directory when running
# through an IDE or `cmake --build`.
set_target_properties(food_festival PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
