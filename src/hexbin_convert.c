#include <stdio.h>
#include "convert_to_bin.h"
#include <string.h>

int main(int argc, char** argv)
{

    if(argc == 1)
    {
        perror("Not enough arguments");
        return -1;
    }

    if(strcmp(argv[1], "-a") == 0 || strcmp(argv[1], "-b") == 0)
    {
        hex_to_bin_convertion(argv[2]);
    }
    else
    {
        perror("To use this utility you need to specify -a (for hex to bin convertion) or -b (for bin to hex convertion)");
        return -1;
    }

    return 0;

    // printf("%s\n",argv[1]);
    // hex_to_bin_convertion(argv[1]);
}