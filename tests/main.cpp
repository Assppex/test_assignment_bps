#include <gtest/gtest.h>

extern "C"
{
    #include "convert_to_bin.h"
}

static const uint8_t test1_real_data[] = {0x30, 0x31, 0x32, 0x20}; 
static const uint8_t test2_real_data[] = {0x30, 0x32, 0x32, 0x20}; 

TEST(hex_to_bin_convertion, is_parsing_working_appropriatley)
{
    uint8_t* buffer = hex_to_bin_covertion();
    
    for(int i = 0; i < 4; i++)
    {
        ASSERT_EQ(test1_real_data[i], buffer[i]);
    }
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest();
    return RUN_ALL_TESTS();
};