# Minimal dependency-free test runner. Swap in GoogleTest or Catch2 when the
# project needs more than simple assertions.
add_executable(fep_tests test_main.cpp)
target_link_libraries(fep_tests PRIVATE fep_core fep_warnings)

add_test(NAME fep_tests COMMAND fep_tests)
