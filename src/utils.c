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

void write_output(const char* filename, const char* new_file_ext, char* out_str)
{
    if(!out_str)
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

    fwrite(out_str, sizeof(char), strlen(out_str), file);

    fclose(file);
}

FILE* read_input(const char* filename, struct stat* st)
{
    if(stat(filename, st) != 0)
    {
        printf("No file with input name\n");
        return NULL;
    }

    return(fopen(filename, "r"));
}


static const char* get_file_ext(const char* filename)
{
    const char* dot = strrchr(filename, '.');
    if(!dot || dot == filename) return "";
    return dot + 1;
}

bool check_file_ext(const char* filename, const char* desired_ext)
{
    return strcmp(get_file_ext(filename), desired_ext) == 0;
}