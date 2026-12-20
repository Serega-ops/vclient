cmake_minimum_required(VERSION 3.16)
project(vclient VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS program_options)
find_package(PkgConfig REQUIRED)
pkg_check_modules(CRYPTOPP REQUIRED libcrypto++)

add_library(vclient_core STATIC
    src/interface.cpp
    src/data_reader.cpp
    src/data_writer.cpp
    src/authenticator.cpp
    src/communicator.cpp)
target_include_directories(vclient_core PUBLIC include ${CRYPTOPP_INCLUDE_DIRS})
target_link_libraries(vclient_core PUBLIC
    Boost::program_options
    ${CRYPTOPP_LIBRARIES}
    pthread)

add_executable(vclient src/main.cpp)
target_link_libraries(vclient PRIVATE vclient_core)

add_executable(vclient_tests tests/test_main.cpp)
target_link_libraries(vclient_tests PRIVATE vclient_core unittest++)

enable_testing()
add_test(NAME vclient_tests COMMAND vclient_tests)
