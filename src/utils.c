#include "utils.h"
#include <stdlib.h>
#include <string.h>

void custom_printf(const char* fmt, ...)
{
    #ifdef DEBUG
        va_list list;
        va_start(list, fmt);
        vprintf(fmt, list);
        va_end(list);
    #endif
}

void write_output(const char* filename, const char* new_file_ext, uint8_t* buffer, int buffer_size)
{
    if(!buffer)
    {
        return;
    }

    int new_filename_len = strlen(filename) + strlen(new_file_ext) + 1; ///< /0 в конце поэтому +1
    char* new_filename = (char*)malloc(new_filename_len);

    if(!new_filename)
    {
        perror("Error allocating from heap");
        return;
    }
    snprintf(new_filename, new_filename_len, "%s%s", filename, new_file_ext);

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
        out_str[i] = ascii_table_printable[buffer[i] - 32].symbol;
    }

    fwrite(out_str, sizeof(char), strlen(out_str), file);

    free(out_str);
    fclose(file);

    if(buffer)
    {
        free(buffer);
    }
}

FILE* read_input(const char* filename, struct stat* st)
{
    if(stat(filename, st) != 0)
    {
        perror("No such file with input name");
        return NULL;
    }

    return(fopen(filename, "r"));

  
}