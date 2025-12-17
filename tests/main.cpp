#include <gtest/gtest.h>

extern "C"
{
    #include "convert_to_bin.h"
}

TEST(hex_to_bin_convertion, is_hex_to_bin_conv_ok_test)
{
    ASSERT_EQ(1,1);
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest();
    return RUN_ALL_TESTS();
};