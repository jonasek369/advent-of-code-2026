#ifndef AOC_HELPERS_H_
#define AOC_HELPERS_H_

#define STB_DS_IMPLEMENTATION
#include "./stb_ds.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int64_t atoint64(const char *str, int n) {
    int64_t result = 0;
    int64_t sign = 1;
    int i = 0;

    if(str[0] != '\0' && str[0] == '-'){
        sign = -1;
        i++;
    }

    while (i < n && str[i] != '\0') {
        result = result * 10 + (str[i] - '0');
        i++;
    }

    return result * sign;
}

char* read_input(const char* path){
    FILE *fp = fopen(path, "r");
    int ch;

    if (fp == NULL){
        printf("Unable to open file.");
        return NULL;
    }

    char* file_data = NULL;

    while ((ch = fgetc(fp)) != EOF)
        arrput(file_data, (char)ch);
    arrput(file_data, 0);
    fclose(fp);

    return file_data;
}

#endif // AOC_HELPERS_H_