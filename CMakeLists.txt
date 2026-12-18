cmake_minimum_required(VERSION 3.20)

project(alg VERSION 1.0 LANGUAGES CXX)

# Build-module switches. Only the LeetCode module and its tests are enabled
# by default; the other modules remain available through the cache options.
option(BUILD_ALG_NOTES "Build alg_notes module" OFF)
option(BUILD_LEETCODE "Build oj/leetcode module" ON)
option(BUILD_OJ_PAT "Build oj/pat module" OFF)
option(BUILD_OJ_NOWCODER "Build oj/nowcoder module" OFF)
option(BUILD_OJ_LADDER "Build oj/ladder module" OFF)

include(CTest)
message(STATUS
        "Modules: leetcode=${BUILD_LEETCODE}, pat=${BUILD_OJ_PAT}, "
        "nowcoder=${BUILD_OJ_NOWCODER}, ladder=${BUILD_OJ_LADDER}, "
        "alg_notes=${BUILD_ALG_NOTES}, tests=${BUILD_TESTING}")

# Export compile_commands.json (build dir) for clangd LSP in nvim
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


if (MSVC)
    add_compile_options("/utf-8")
endif ()
if (WIN32)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif ()

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "build type" FORCE)
endif ()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")


# input: D:/dev/workspace/clion/cpp_complex/oj/pat/pat_121_151_a.cpp
# output: pat_pat_121_151_a
# implement as get_better_target_name
function(get_better_target_name out path)
    string(FIND ${path} "/" index0 REVERSE)
    string(SUBSTRING ${path} 0 ${index0} rest)
    string(FIND ${rest} "/" index1 REVERSE)
    math(EXPR index1 "${index1} + 1" OUTPUT_FORMAT DECIMAL)
    string(SUBSTRING ${path} ${index1} -1 rest)
    string(REGEX REPLACE "/" "_" rest ${rest})
    get_filename_component(rest ${rest} NAME_WE)
    set(${out} ${rest} PARENT_SCOPE)
endfunction()

if (BUILD_ALG_NOTES)
    add_subdirectory(alg_notes)
endif ()

if (BUILD_LEETCODE OR BUILD_OJ_PAT OR BUILD_OJ_NOWCODER OR BUILD_OJ_LADDER)
    add_subdirectory(oj)
endif ()

if (BUILD_TESTING)
    add_subdirectory(tests)
endif ()
