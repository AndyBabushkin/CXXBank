cmake_minimum_required(VERSION 3.20)
project(CXXBank VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(src)

# Bank Server executable
add_executable(CXXBankServer src/server/main.cpp)
target_link_libraries(CXXBankServer PRIVATE CXXBankCore)

# ATM Client executable
add_executable(CXXBankClient src/client/main.cpp)
target_link_libraries(CXXBankClient PRIVATE CXXBankCore)

option(BUILD_TESTS "Build tests" ON)

if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
