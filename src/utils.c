#include "utils.h"
#include <stdio.h>

/**
 * @brief Обертка printf, которая работает только при определенном макросе DEBUG
 * 
 * @param args 
 * @param fmt 
 */
void custom_printf(const char* fmt, ...)
{
    #ifdef DEBUG
        va_list list;
        va_start(list, fmt);
        vprintf(fmt, list);
        va_end(list);
    #endif
}