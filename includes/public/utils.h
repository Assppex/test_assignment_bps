#ifndef __UTILS__
#define __UTILS__

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdbool.h>


/**
 * @brief Один hex символ занимает 4 бита, поскольку макс значение F = 15_10 = 1111_2, 
 * один байт = 8 бит => 2 hex символа
 */
#define HEX_SYM_IN_BYTE 2 

typedef struct 
{
    uint8_t* buffer;
    int buffer_size;
}parse_return_t;

#define RETURN_NULL_PARSE (parse_return_t){.buffer = NULL, .buffer_size = 0}
#define HELP_STRING "This utility is used to convert ASCII HEX content to BIN and vice versa\n"\
"To convert from .hex to .bin --> use -tobin option, input file ought to have .hex extension and consist only of hex number without spaces and other special symbols, for an instanace: \"30313220\"\n"\
"To convert from .bin to .hex ---> use -tohex option, input file ought to have .bin extension, for an instance : \"012 \"\n"

/**
 * @brief Обертка printf, которая работает только при определенном макросе DEBUG
 * 
 * @param args 
 * @param fmt 
 */
void custom_printf(const char* fmt, ...);

/**
 * @brief Запись выходного результата
 * 
 * @param filename 
 * @param new_file_ext 
 * @param out_str
 */
void write_output(const char* filename, const char* new_file_ext, char* out_str);

/**
 * @brief Чтение входного файла

 * @param filename 
 * @param st
 */
FILE* read_input(const char* filename, struct stat* st);


/**
 * @brief Проверка расширения файла на корректность
 * 
 * @param filename 
 * @param desired_ext 
 * @return true 
 * @return false 
 */
bool check_file_ext(const char* filename, const char* desired_ext);

#endif