add_executable(vm_tests
        core/test_chunk.cpp
        frontend/test_scanner.cpp
)

target_include_directories(vm_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(vm_tests PRIVATE core frontend GTest::gtest_main GTest::gtest)

add_test(NAME test_chunk COMMAND vm_tests)
add_test(NAME test_scanner COMMAND vm_tests)