cmake_minimum_required(VERSION 3.16)

project(Gomoku LANGUAGES CXX)

# Nếu không truyền -DCMAKE_BUILD_TYPE thì mặc định là Release để tránh build -O0 bị chậm
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 17) # Có thể đổi thành 20 nếu muốn dùng <bit> (std::countr_zero)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(gomoku
    main.cpp
    board_func/board.cpp
    MCTS_func/MCTS.cpp
)

target_include_directories(gomoku PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Cờ tối ưu cho GCC / Clang
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(gomoku PRIVATE
        # Luôn bật AVX2 và BMI2/POPCNT ở cả Debug lẫn Release để không bị lỗi compile
        $<$<CONFIG:Debug>:-O0 -g -Wall -Wextra -mavx2 -mbmi2 -mpopcnt>
        # Release: tối ưu cao nhất cho đúng CPU máy hiện tại
        $<$<CONFIG:Release>:-O3 -march=native -DNDEBUG>
    )
elseif(MSVC)
    target_compile_options(gomoku PRIVATE
        $<$<CONFIG:Debug>:/Od /Zi /arch:AVX2>
        $<$<CONFIG:Release>:/O2 /arch:AVX2 /DNDEBUG>
    )
endif()

# Bật LTO (Link Time Optimization) ở chế độ Release
# Giúp compiler inline hàm giữa board.cpp, MCTS.cpp và main.cpp
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported OUTPUT ipo_error)
if(ipo_supported)
    set_property(TARGET gomoku PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
endif()