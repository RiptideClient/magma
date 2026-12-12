add_executable(magma_test test.cpp)
target_link_libraries(magma_test PRIVATE magma::magma)
add_test(NAME magma_test COMMAND magma_test)