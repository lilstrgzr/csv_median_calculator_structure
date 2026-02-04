cmake_minimum_required(VERSION 3.23)
project(csv_median_calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# ===================== BOOST =====================
FetchContent_Declare(
    boost
    URL https://boostorg.jfrog.io/artifactory/main/release/1.84.0/source/boost_1_84_0.tar.gz
)
FetchContent_MakeAvailable(boost)

# ===================== SPDLOG =====================
FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.13.0
)
FetchContent_MakeAvailable(spdlog)

# ===================== TOML++ =====================
FetchContent_Declare(
    tomlplusplus
    GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
    GIT_TAG v3.4.0
)
FetchContent_MakeAvailable(tomlplusplus)

# ===================== TARGET =====================
add_executable(csv_median_calculator
    src/main.cpp
    src/config/config.cpp
    src/fs/file_scanner.cpp
    src/csv/csv_parser.cpp
    src/median/median_calculator.cpp
)

target_include_directories(csv_median_calculator PRIVATE src)

target_link_libraries(csv_median_calculator
    PRIVATE
        Boost::program_options
        Boost::accumulators
        spdlog::spdlog
        tomlplusplus::tomlplusplus
)