#include "convert_to_bin.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include "utils.h"
#include <string.h>
#include <stdbool.h>

#define RETURN_NULL_PARSE (parse_return_t){.buffer = NULL, .buffer_size = 0}

static parse_return_t parse_hex(const char*);
static void convert_buffer_to_bin(const char*, uint8_t* , int);
/**
 * @brief Один hex символ занимает 4 бита, поскольку макс значение F = 15_10 = 1111_2, 
 * один байт = 8 бит => 2 hex символа
 */
#define HEX_SYM_IN_BYTE 2 

void hex_to_bin_convertion(const char* filename)
{
    parse_return_t ret = parse_hex(filename);
    convert_buffer_to_bin(filename, ret.buffer, ret.buffer_size);
};

/**
 * @brief Функция парсит байты из hex файла
 * 
 */
static parse_return_t parse_hex(const char* filename)
{
    struct stat st = {0,};

    if(stat(filename, &st) != 0)
    {
        perror("No such file with input name");
        return RETURN_NULL_PARSE;
    }

    FILE* file = fopen(filename, "r");

    if(!file)
    {
        perror("Error opening input file");
        return (parse_return_t){.buffer = NULL, .buffer_size = 0};;
    }

    int bytes_size = st.st_size / 2;
    int out_buffer_size = st.st_size % 2 == 0 ? bytes_size : bytes_size + 1;

    /**
     * @brief На случай если байт в последовательности окажется нечетное количество - дополняем
     * 
     */

    uint8_t* out_buffer = (uint8_t*)malloc(out_buffer_size);

    if(!out_buffer)
    {
        perror("Error allocationg from heap");
        return RETURN_NULL_PARSE;
    }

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
        char* endptr = NULL;
        long cast_res = strtol(buffer, &endptr, 16);

        if(endptr == buffer || *endptr)
        {
            printf("Bad input data: there is at least one non HEX symbol in provided file\n");
            free(out_buffer);
            return RETURN_NULL_PARSE;
        }

        out_buffer[counter] = (uint8_t)cast_res;
        custom_printf(
            "first_hex: %d, second_hex: %d, result_byte: 0x%x\n", 
            buffer[0], 
            buffer[1], 
            out_buffer[counter]
        );

        buffer[1] = 0; ///<в случае если количество нечетное дополняем нулем

        counter++;
    };
    fclose(file);
    return (parse_return_t){.buffer = out_buffer, .buffer_size = out_buffer_size};
};

static void convert_buffer_to_bin(const char* filename, uint8_t* buffer, int buffer_size)
{
    if(!buffer)
    {
        return;
    }

    char* new_filename = (char*)malloc(strlen(filename) + 3);

    if(!new_filename)
    {
        perror("Error allocating from heap");
        return;
    }

    sprintf(new_filename, "%s.bin", filename);

    FILE* file = fopen(new_filename, "wb");
    
    if(!file)
    {
        perror("Can not create output file");
        return;
    }

    free(new_filename);

    char* out_str = (char*)malloc(buffer_size + 1);
    out_str[buffer_size] = '\0';

    if(!out_str)
    {
        perror("Error allocating from heap");
        fclose(file);
        return;
    }

    for(int i = 0; i < buffer_size; i++)
    {
        out_str[i] = ASCII_PRINTABLE[buffer[i] - 32];
    }

    fwrite(out_str, sizeof(char), strlen(out_str), file);

    free(out_str);
    fclose(file);

    if(buffer)
    {
        free(buffer);
    }
}