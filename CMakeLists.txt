cmake_minimum_required(VERSION 3.20)
project(CENT VERSION 0.2.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(OpenSSL REQUIRED)
add_library(cent_core
  src/cryptography/hash.cpp
  src/cryptography/secp256k1.cpp
  src/transactions/transaction.cpp
  src/wallet/keystore.cpp
  src/networking/p2p.cpp
  src/rpc/server.cpp
  src/blockchain/merkle.cpp
  src/consensus/economics.cpp
  src/consensus/ledger.cpp
  src/blockchain/block.cpp
  src/storage/chain_store.cpp
)
target_include_directories(cent_core PUBLIC include)
target_link_libraries(cent_core PUBLIC OpenSSL::Crypto)
find_package(Threads REQUIRED)
target_link_libraries(cent_core PUBLIC Threads::Threads)
target_compile_options(cent_core PRIVATE -Wall -Wextra -Wpedantic)
add_executable(cent src/main.cpp)
target_link_libraries(cent PRIVATE cent_core)
enable_testing()
add_executable(cent_tests tests/test_core.cpp)
target_link_libraries(cent_tests PRIVATE cent_core)
add_test(NAME cent_core_tests COMMAND cent_tests)
install(TARGETS cent RUNTIME DESTINATION bin)
