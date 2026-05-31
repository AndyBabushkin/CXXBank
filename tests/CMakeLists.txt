include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

add_executable(CXXBankTests
    test_money.cpp
    test_accounts.cpp
    test_bank_service.cpp
    test_repository.cpp
    test_category_ledger.cpp
    test_protocol.cpp
    test_persistence.cpp
    test_functional.cpp
    test_patterns.cpp
    test_coroutines.cpp
)

target_link_libraries(CXXBankTests PRIVATE CXXBankCore GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(CXXBankTests)
