#include "convert_to_bin.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include <string.h>
#include <stdbool.h>

static const char ASCII_PRINTABLE[] = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";

static parse_return_t parse_hex(const char*);

void hex_to_bin_convertion(const char* filename)
{
    if(!check_file_ext(filename, "hex"))
    {
        printf("Input file has wrong extenstion (not .hex)\n");
        return;
    }
    
    parse_return_t ret = parse_hex(filename);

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
        out_str[i] = ASCII_PRINTABLE[ret.buffer[i] - 32];
    }

    free(ret.buffer);

    write_output(filename, ".bin", out_str);

    free(out_str);
};

/**
 * @brief Функция парсит байты из hex файла
 * 
 */
static parse_return_t parse_hex(const char* filename)
{
    struct stat st = {0,};

    FILE* file = read_input(filename, &st);
    if(!file)
    {
        return (parse_return_t){.buffer = NULL, .buffer_size = 0};;
    }

     /**
     * @brief На случай если байт в последовательности окажется нечетное количество - дополняем
     * @details char занимает 1 байт, в одном 16-ричный символ занимает 4 бита => посчитать количество байт
     * в 16 ричном виде несложно при заранее определенной форме записи типа "30313220", т.е. без лишних символов
     */
    int bytes_size = st.st_size / 2;
    int out_buffer_size = st.st_size % 2 == 0 ? bytes_size : bytes_size + 1;

    uint8_t* out_buffer = (uint8_t*)malloc(out_buffer_size);

    if(!out_buffer)
    {
        perror("Error allocationg from heap");
        fclose(file);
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
        
        /**
         * @brief Поскольку изначально я отталкивался от входного формата по типу "30313220", 
         * надо запретить наличие пробелов и прочих не hex символов
         * endptr == buffer ---> ошибка преобразования
         * *endptr ---> не hex символ в середине строки
         * buffer[0] == ' ' ---> первый из двух символов это пробел (байты разделены пробелом: 30 313220)
         */
        if(endptr == buffer || *endptr || buffer[0] == ' ')
        {   
            printf("Bad input data: there is at least one non HEX symbol in provided file\n");
            free(out_buffer);
            fclose(file);
            return RETURN_NULL_PARSE;
        }

        out_buffer[counter] = (uint8_t)cast_res;
        custom_printf(
            "first_hex: %d, second_hex: %d, result_byte: 0x%x\n", 
            buffer[0], 
            buffer[1], 
            out_buffer[counter]
        );

        buffer[1] = 0; ///<В случае если количество нечетное дополняем нулем

        counter++;
    };
    fclose(file);
    return (parse_return_t){.buffer = out_buffer, .buffer_size = out_buffer_size};
};