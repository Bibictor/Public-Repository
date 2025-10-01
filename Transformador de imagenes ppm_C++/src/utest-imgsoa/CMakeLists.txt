# Executable for all unit tests with list of sources
# For example, you may have one ∗_test.cpp for each ∗.cpp in img−soa
add_executable(utest-imgsoa
        test_imagesoa.cpp)
# Library dependencies
target_link_libraries(utest-imgsoa PRIVATE common imgsoa GTest::gtest_main Microsoft.GSL::GSL)