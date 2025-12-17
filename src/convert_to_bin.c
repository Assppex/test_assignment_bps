#include "convert_to_bin.h"
#include <stddef.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>

static uint8_t* parse_hex(char*);

/**
 * @brief Для вывода 8 битного числа в бинарном виде (дебаг)
 * 
 * @param num 
 */
void print_bin(uint8_t num)
{
    #ifdef DEBUG
    for(int i = 8; i > 0; i--)
    {
        printf("%d", (num >> i) & 1);
    }

    printf("\n");
    #endif
}
/**
 * @brief Один hex символ занимает 4 бита, поскольку макс значение F = 15_10 = 1111_2, 
 * один байт = 8 бит => 2 hex символа
 */
#define HEX_SYM_IN_BYTE 2 

void hex_to_bin_covertion()
{
    parse_hex("test.hex");
};

/**
 * @brief Функция парсит байты из hex файла
 * 
 */
static uint8_t* parse_hex(char* filename)
{
    struct stat st = {0,};

    if(stat(filename, &st) != 0)
    {
        return NULL;
    }

    FILE* file = fopen(filename, "r");

    if(!file)
    {
        return NULL;
    }

    uint8_t* out_buffer = (uint8_t*)malloc(st.st_size / 2);

    uint8_t buffer[2] = {0,};
    size_t read_bytes = 0;
    int counter = 0;

    while((read_bytes = fread(buffer, sizeof(uint8_t), HEX_SYM_IN_BYTE, file)) > 0)
    {
        // memcpy(out_buffer, buffer, sizeof(buffer));
        printf("one: %d, two: %d \n", buffer[0], buffer[1]);
        print_bin(buffer[0]);
        // printf("hex formation: %x \n", buffer[0] << 4 | buffer[1]);
    };

    return NULL;
};