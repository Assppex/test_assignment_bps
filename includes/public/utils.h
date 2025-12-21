#ifndef __UTILS__
#define __UTILS__

#include <stdarg.h>
#include <stdint.h>
#include "ascii_table.h"
#include <stdio.h>
#include <sys/stat.h>

typedef struct 
{
    uint8_t* buffer;
    int buffer_size;
}parse_return_t;

#define RETURN_NULL_PARSE (parse_return_t){.buffer = NULL, .buffer_size = 0}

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
 * @param buffer 
 * @param buffer_size 
 */
void write_output(const char* filename, const char* new_file_ext, uint8_t* buffer, int buffer_size);

/**
 * @brief Чтение входного файла

 * @param filename 
 * @param st
 */
FILE* read_input(const char* filename, struct stat* st);

#endif