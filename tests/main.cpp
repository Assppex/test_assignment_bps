#include <gtest/gtest.h>

extern "C"
{
    #include "convert_to_bin.h"
}

TEST(hex_to_bin_convertion, is_parsing_working_appropriatley)
{
    #define TEST_CASES_SIZE 4
    const char* test_cases[] = 
    {
        "30313220",
        "6A6AF101FF",
        "10",
        ""
    };

    const uint8_t test_expectations[][5] =
    {
        {0x30, 0x31,0x32, 0x20},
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

        uint8_t* buffer = hex_to_bin_covertion("test.hex");
        
        for(int j = 0; j < strlen(test_cases[i]) / 2; j++)
        {
            ASSERT_EQ(test_expectations[i][j], buffer[j]);
        }

        if(buffer)
        {
            free(buffer);
        }
    }
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest();
    return RUN_ALL_TESTS();
};