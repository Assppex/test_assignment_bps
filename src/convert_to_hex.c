#include "convert_to_hex.h"
#include "utils.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char hex_base [] = {"0123456789ABCDEF"};

static parse_return_t parse_bin(const char* filename);

void bin_to_hex_convertion(const char* filename)
{
    if(!check_file_ext(filename, "bin"))
    {
        printf("Input file has wrong extenstion (not .bin)\n");
        return;
    }

    parse_return_t ret = parse_bin(filename);

    if(!ret.buffer)
    {
        return;
    }

    char* out_str = (char*)malloc(ret.buffer_size + 1);
    out_str[ret.buffer_size] = '\0';

    if(!out_str)
    {
        perror("Error allocating from heap");
        return;
    }

    for(int i = 0; i < ret.buffer_size; i++)
    {
        custom_printf("num: %d sym:%c\n", ret.buffer[i], hex_base[ret.buffer[i]]);
        out_str[i] = hex_base[ret.buffer[i]];
        
    }

    free(ret.buffer);

    write_output(filename, ".hex", out_str);

    free(out_str);
};

static parse_return_t parse_bin(const char* filename)
{
    struct stat st = {0,};

    FILE* file = read_input(filename, &st);
    if(!file)
    {
        return (parse_return_t){.buffer = NULL, .buffer_size = 0};;
    }

    /**
     * @brief Логика та же, один байт - это два hex числа, если у нас было прочитано
     * 4 символа "012 "(+пробел), в выходном фале - это 30313220 --> 8 байт
     */
    uint8_t* out_buffer = (uint8_t*)malloc(st.st_size * HEX_SYM_IN_BYTE);
    if(!out_buffer)
    {
        perror("Error allocating from heap");
        return RETURN_NULL_PARSE;
    }
    else if(st.st_size == 0)
    {
        perror("Input file is empty");
        return RETURN_NULL_PARSE;
    }

    int current_symb = 0;
    int counter = 0;
    
    while ((current_symb = fgetc(file)) != EOF) 
    {
        out_buffer[counter] = current_symb >> 4; //<выделили старший разряд сдвинув младшие 4 бита, то есть правый hex символ
        out_buffer[counter + 1] = current_symb & 0XF;//<выделили младший разряд побитово умножив на 0b00001111

        custom_printf("byte: %x%x\n", out_buffer[counter], out_buffer[counter + 1]);
        counter+=2;
    }

    fclose(file);

    return (parse_return_t){.buffer = out_buffer, .buffer_size = counter};
};