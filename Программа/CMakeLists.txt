cmake_minimum_required(VERSION 3.16)
project(hypergraph_bfs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(hypergraph_lib
    src/hypergraph.cpp
)
target_include_directories(hypergraph_lib PUBLIC include)

add_executable(hypergraph_demo src/example.cpp)
target_link_libraries(hypergraph_demo PRIVATE hypergraph_lib)

enable_testing()

add_executable(hypergraph_tests tests/test_hypergraph.cpp)
target_link_libraries(hypergraph_tests PRIVATE hypergraph_lib)
add_test(NAME hypergraph_tests COMMAND hypergraph_tests)
