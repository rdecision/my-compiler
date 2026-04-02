cmake_minimum_required(VERSION 3.28)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
project(vm)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.15.2 # Standard stable version
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_subdirectory(src/core)
add_subdirectory(src/frontend)
add_subdirectory(src/debugger)
add_subdirectory(src/interpreter)
add_subdirectory(test)

add_executable(vm src/main.cpp)
target_link_libraries(vm PRIVATE
    interpreter
    frontend
    core
    debugger
)


#FetchContent_Declare(
#        asmjit
#        GIT_REPOSITORY https://github.com/asmjit/asmjit
#        GIT_TAG master   # or a real version like 2024-05-02
#)

#FetchContent_MakeAvailable(asmjit)
#target_link_libraries(core PUBLIC asmjit)

