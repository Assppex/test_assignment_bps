#include <stdio.h>
#include "convert_to_bin.h"
#include "convert_to_hex.h"
#include "utils.h"
#include <string.h>

int main(int argc, char** argv)
{

    if(argc == 1)
    {
        perror("Not enough arguments");
        return -1;
    }

    if(strcmp(argv[1], "-tobin") == 0)
    {
        hex_to_bin_convertion(argv[2]);
    }
    else if (strcmp(argv[1], "-tohex") == 0)
    {
        bin_to_hex_convertion(argv[2]);
    }
    else if (strcmp(argv[1], "-h") == 0)
    {
        printf(HELP_STRING);
    }
    else
    {
        perror("To use this utility you need to specify -tobin (for hex to bin convertion) or -tohex (for bin to hex convertion), use -h option for help");
        return -1;
    }

    return 0;

    // printf("%s\n",argv[1]);
    // hex_to_bin_convertion(argv[1]);
}