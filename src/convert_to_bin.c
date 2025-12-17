#include "convert_to_bin.h"
#include <stddef.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include "utils.h"

static uint8_t* parse_hex(char*);
/**
 * @brief Один hex символ занимает 4 бита, поскольку макс значение F = 15_10 = 1111_2, 
 * один байт = 8 бит => 2 hex символа
 */
#define HEX_SYM_IN_BYTE 2 

uint8_t* hex_to_bin_covertion(const char* filename)
{
    return parse_hex("test.hex");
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
        printf("No such file: %s", filename);
        return NULL;
    }

    FILE* file = fopen(filename, "r");

    if(!file)
    {
        return NULL;
    }

    uint8_t* out_buffer = (uint8_t*)malloc(st.st_size / 2 + 1);

    char buffer[2] = {0,};
    size_t read_bytes = 0;
    int counter = 0;

    /**
     * @brief Забираем по 2 символа из файла и "склеиваем" их, тем самым получаем байт
     * 
     */
    while((read_bytes = fread(buffer, sizeof(char), HEX_SYM_IN_BYTE, file)) > 0)
    {   
        /**
         * @brief Максимальное значение которое можно склеить из 2 HEX - это 0XFF = 255, помещается в uint8_t
         */
        out_buffer[counter] = (uint8_t)strtol((char*)buffer, NULL, 16);
        custom_printf(
            "first_hex: %d, second_hex: %d, result_byte: 0x%x\n", 
            buffer[0], 
            buffer[1], 
            out_buffer[counter]
        );
        counter++;
    };
    fclose(file);
    return out_buffer;
};