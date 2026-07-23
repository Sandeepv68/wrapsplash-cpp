include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(wrapsplash_tests test_wrapsplash.cpp)

target_link_libraries(wrapsplash_tests
    wrapsplash++
    GTest::gtest_main
)

add_executable(wrapsplash_behavioral_tests test_behavioral.cpp)

target_link_libraries(wrapsplash_behavioral_tests
    wrapsplash++
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(wrapsplash_tests)
gtest_discover_tests(wrapsplash_behavioral_tests)
