#include <gtest/gtest.h>

extern "C"
{
    #include "utils.h"
    #include "../src/convert_to_bin.c"
}

#ifndef DEBUG
#define DEDEBUG
#endif

TEST(hex_to_bin_convertion, is_parsing_working_appropriatley)
{
    #define TEST_CASES_SIZE 5
    const char* test_cases[] = 
    {
        "30313220",
        "303132200",
        "6A6AF101FF",
        "10",
        ""
    };

    const uint8_t test_expectations[][TEST_CASES_SIZE] =
    {
        {0x30, 0x31,0x32, 0x20},
        {0x30, 0x31,0x32, 0x20, 0x0},
        {0x6A, 0x6A, 0xF1, 0x01, 0xFF},
        {0x10},
        {}
    };

    for(int i = 0; i < TEST_CASES_SIZE; i++)
    {
        FILE* file = fopen("test.hex", "w");

        if(!file)
        {
            FAIL();
        }

        int bytes = fwrite(test_cases[i], sizeof(char), strlen(test_cases[i]), file);

        if(bytes < strlen(test_cases[i]))
        {
            FAIL();
        }

        fclose(file);

        parse_return_t ret = parse_hex("test.hex");
        custom_printf("\n");
        
        for(int j = 0; j < strlen(test_cases[i]) / 2; j++)
        {
            ASSERT_EQ(test_expectations[i][j], ret.buffer[j]);
        }

        if(ret.buffer)
        {
            free(ret.buffer);
        }
    }
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest();
    return RUN_ALL_TESTS();
};