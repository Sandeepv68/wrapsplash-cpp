cmake_minimum_required(VERSION 3.16)
project(wrapsplash++ VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(WRAPSLASH_BUILD_TESTS "Build tests" OFF)
option(WRAPSLASH_BUILD_EXAMPLES "Build examples" OFF)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(WRAPSLASH_IS_TOP_LEVEL ON)
else()
    set(WRAPSLASH_IS_TOP_LEVEL OFF)
endif()

if(WRAPSLASH_IS_TOP_LEVEL)
    set(WRAPSLASH_BUILD_TESTS ON)
    set(WRAPSLASH_BUILD_EXAMPLES ON)
endif()

find_package(CURL REQUIRED)
find_package(nlohmann_json 3.11 REQUIRED)
find_package(OpenSSL REQUIRED)

add_library(wrapsplash++ STATIC
    src/sha256.cpp
    src/http_client.cpp
    src/wrapsplash.cpp
)

target_include_directories(wrapsplash++ PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(wrapsplash++ PUBLIC
    CURL::libcurl
    nlohmann_json::nlohmann_json
    OpenSSL::Crypto
)

target_compile_features(wrapsplash++ PUBLIC cxx_std_20)

if(WRAPSLASH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(WRAPSLASH_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

include(GNUInstallDirs)

install(TARGETS wrapsplash++
    EXPORT wrapsplash++Targets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY include/wrapsplash DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT wrapsplash++Targets
    FILE wrapsplash++Targets.cmake
    NAMESPACE wrapsplash++::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/wrapsplash++
)

include(CMakePackageConfigHelpers)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/wrapsplash++Config.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/wrapsplash++Config.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/wrapsplash++
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/wrapsplash++ConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/wrapsplash++Config.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/wrapsplash++ConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/wrapsplash++
)
