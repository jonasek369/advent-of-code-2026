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

#ifdef __linux__
void itoa(int num, char *str, int base) {
    int i = 0;
    int isNegative = 0;

    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }

    if (num < 0 && base == 10) {
        isNegative = 1;
        num = -num;
    }

    while (num > 0) {
        int remainder = num % base;

        if (remainder < 10)
            str[i++] = remainder + '0';
        else
            str[i++] = remainder - 10 + 'A';

        num /= base;
    }

    if (isNegative) {
        str[i++] = '-';
    }

    str[i] = '\0';

    int start = 0, end = i - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}
#endif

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