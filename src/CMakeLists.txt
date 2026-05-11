add_library(CXXBankCore STATIC
    core/domain/AccountBase.cpp
    core/services/BankService.cpp
    core/storage/FilePersistence.cpp
    core/network/Protocol.cpp
    server/BankServer.cpp
    server/RequestHandler.cpp
    client/ATMClient.cpp
    client/ConsoleUI.cpp
)

target_include_directories(CXXBankCore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/third_party
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(CXXBankCore PRIVATE -fcoroutines)
endif()

find_package(Threads REQUIRED)
target_link_libraries(CXXBankCore PUBLIC Threads::Threads)
