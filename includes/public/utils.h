#ifndef __UTILS__
#define __UTILS__

#include "ascii_table.h"

#include <stdarg.h>
#include <stdint.h>
typedef struct 
{
    uint8_t* buffer;
    int buffer_size;
}parse_return_t;

/**
 * @brief Поскольку в массиве ниже все символы отсортированы по возрастанию от 32 до 126
 * через ascii_table_printable[n - 32] , где n - это код символа, мы можем получать расшифровку в ASCII, сложность O(1)
 * 
 */
static const char ASCII_PRINTABLE[] = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
void custom_printf(const char* fmt, ...);

#endif