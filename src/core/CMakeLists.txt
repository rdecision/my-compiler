add_library(core STATIC
        chunk.cpp
        value.cpp
        virtualmachine.cpp
)
target_include_directories(core
        PUBLIC ${CMAKE_SOURCE_DIR}/include
)

# Enable experimental C++20 modules support for GCC (CLion profile uses g++-13)
target_compile_options(core PRIVATE -fmodules-ts)
