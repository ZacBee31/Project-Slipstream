cmake_minimum_required(VERSION 4.2)
project(slipstream)

set(CMAKE_CXX_STANDARD 23)

include_directories(include)

add_executable(MDClient
                src/MDClient.cpp
                src/csvParser.cpp
                include/csvParser.h
                src/MappedFile.cpp
                include/MappedFile.h
                include/types.h)

add_executable(OEClient
            src/OEClient.cpp
            src/csvParser.cpp
            include/csvParser.h
            src/MappedFile.cpp
            include/MappedFile.h
            include/types.h)

add_library(slipstream_codec
                include/libslipstream_codec.h
                src/libslipstream_codec.cpp
                include/types.h)

add_library(orderbook
                src/orderbook.cpp
                include/orderbook.h)

target_include_directories(orderbook PUBLIC include)

add_executable(orderbook_tests
                tests/orderbook_tests.cpp)
target_link_libraries(orderbook_tests PRIVATE orderbook)

add_executable(orderbook_bench
                bench/orderbook_bench.cpp)
target_link_libraries(orderbook_bench PRIVATE orderbook)


add_executable(codec_and_parser_tests
                tests/codec_and_parser_tests.cpp
                src/csvParser.cpp)
target_link_libraries(codec_and_parser_tests PRIVATE slipstream_codec)

