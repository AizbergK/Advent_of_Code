cmake_minimum_required(VERSION 4.5)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "Use an out-of-source build.")
endif()

project(Advent_of_Code LANGUAGES CXX)

# C++23 and standard library modules
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

# Shared headers and puzzle data
set(CPP_UTILS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/utils/cpp")
set(DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/utils")

# Discover all solutions
file(GLOB SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/20[0-9][0-9]/cpp/*.cpp"
)

foreach(SOURCE IN LISTS SOURCES)

    get_filename_component(DIRECTORY "${SOURCE}" DIRECTORY)
    get_filename_component(YEAR_DIRECTORY "${DIRECTORY}" DIRECTORY)
    get_filename_component(YEAR "${YEAR_DIRECTORY}" NAME)
    get_filename_component(NAME "${SOURCE}" NAME_WE)

    set(TARGET "aoc_${YEAR}_${NAME}")

    add_executable(${TARGET} "${SOURCE}")

    target_include_directories(${TARGET} PRIVATE
        "${CPP_UTILS_DIR}"
    )

    target_compile_definitions(${TARGET} PRIVATE
        AOC_DATA_DIR="${DATA_DIR}"
    )

    if(MSVC)
        target_compile_options(${TARGET} PRIVATE /utf-8)
    endif()

    set_target_properties(${TARGET} PROPERTIES
        OUTPUT_NAME "${NAME}"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/${YEAR}"
        PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/pdb/${YEAR}"
    )

endforeach()