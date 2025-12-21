#include <gtest/gtest.h>

extern "C"
{
    #include "utils.h"
    #include "../src/convert_to_bin.c"
    #include "../src/convert_to_hex.c"
}

#ifndef DEBUG
#define DEDEBUG
#endif

TEST(hex_to_bin_convertion, is_parsing_working_appropriatley)
{
    #define HEX_TEST_CASES_SIZE 9
    const char* test_cases[] = 
    {
        "30313220",
        "303132200",
        "6A6AF101FF",
        "10",
        "",
        "6U6D",
        "7A7BU",
        "30 313220",
        "3,0313220"
    };

    const uint8_t test_expectations[][5] =
    {
        {0x30, 0x31,0x32, 0x20},
        {0x30, 0x31,0x32, 0x20, 0x0},
        {0x6A, 0x6A, 0xF1, 0x01, 0xFF},
        {0x10},
        {0xFF, 0xFF}, /// < В рамках данного теста значит некорректный или пустой инпут
        {0xFF, 0xFF},
        {0xFF, 0xFF},
        {0xFF, 0xFF},
        {0xFF, 0xFF},
    };

    for(int i = 0; i < HEX_TEST_CASES_SIZE; i++)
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
        
        if(ret.buffer)
        {
            for(int j = 0; j < strlen(test_cases[i]) / 2; j++)
            {
                ASSERT_EQ(test_expectations[i][j], ret.buffer[j]);
            }
        }
        else
        {
            ASSERT_EQ(test_expectations[i][0], 0xFF);
            ASSERT_EQ(test_expectations[i][1], 0xFF);
        }

        if(ret.buffer)
        {
            free(ret.buffer);
        }
    }
};

TEST(bin_to_hex_convertion, is_parsing_working_appropriatley)
{
    #define BIN_TEST_CASES_SIZE 5
    const char* test_cases[] = 
    {
        "012 ",
        "A",
        "\n",
        "",
        " \r\n"
    };

    const uint8_t test_expectations[][10] =
    {
        {0x3, 0x0, 0x3, 0x1,0x3, 0x2, 0x2, 0x0},
        {0x4, 0x1},
        {0x0, 0xA},
        {0xFF, 0xFF}, /// < В рамках данного теста значит некорректный или пустой инпут
        {0x2, 0x0, 0x0, 0xD,0X0, 0xA},
    };

    for(int i = 0; i < BIN_TEST_CASES_SIZE; i++)
    {
        FILE* file = fopen("test.bin", "w");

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

        parse_return_t ret = parse_bin("test.bin");
        custom_printf("\n");
        
        if(ret.buffer)
        {
            for(int j = 0; j < strlen(test_cases[i]) / 2; j++)
            {
                ASSERT_EQ(test_expectations[i][j], ret.buffer[j]);
            }
        }
        else
        {
            ASSERT_EQ(test_expectations[i][0], 0xFF);
            ASSERT_EQ(test_expectations[i][1], 0xFF);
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