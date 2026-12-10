cmake_minimum_required(VERSION 3.16)

project(advent_of_code_26 LANGUAGES CXX)

add_executable(day1 1/main.cpp)
target_compile_features(day1 PRIVATE cxx_std_11)

# utils.cpp is included by main.cpp and currently omits these headers.
target_precompile_headers(day1 PRIVATE <cstdint> <iterator> <vector>)

# Keep resources beside the executable for its relative file paths.
add_custom_command(TARGET day1 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/1/resources"
        "$<TARGET_FILE_DIR:day1>/resources"
    VERBATIM
)

add_executable(day2 2/main.cpp)
target_compile_features(day2 PRIVATE cxx_std_11)
target_precompile_headers(day2 PRIVATE <cstdint> <iterator> <vector>)

add_executable(day3 3/main.cpp common/map.cpp)
target_compile_features(day3 PRIVATE cxx_std_11)
target_precompile_headers(day3 PRIVATE <cstdint> <iterator> <vector>)

add_executable(day4 4/main.cpp)
target_compile_features(day4 PRIVATE cxx_std_11)
target_precompile_headers(day4 PRIVATE <cstdint> <iterator> <vector>)

add_executable(day5 5/main.cpp)
target_compile_features(day5 PRIVATE cxx_std_11)
target_precompile_headers(day5 PRIVATE <cstdint> <iterator> <vector>)

add_executable(day6 6/main.cpp)
target_compile_features(day6 PRIVATE cxx_std_11)
target_precompile_headers(day6 PRIVATE <cstdint> <iterator> <vector>)

add_executable(day7 7/main.cpp)
target_compile_features(day7 PRIVATE cxx_std_11)
target_precompile_headers(day7 PRIVATE <cstdint> <iterator> <vector>)

add_executable(day8 8/main.cpp)
target_compile_features(day8 PRIVATE cxx_std_11)
target_precompile_headers(day8 PRIVATE <cstdint> <iterator> <vector>)

add_executable(day9 9/main.cpp common/map.cpp)
target_compile_features(day9 PRIVATE cxx_std_11)
target_precompile_headers(day9 PRIVATE <cstdint> <iterator> <vector>)