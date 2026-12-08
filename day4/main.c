#include "../aoc_helpers.h"



uint32_t needed_instructions(char* barcode) {
    size_t length = arrlenu(barcode);

    for (size_t i = 1; i <= length; i++) {
        bool valid = true;
        char pattern[i];

        for (size_t j = 0; j < i; j++) {
            pattern[j] = '?';
        }

        for (size_t j = 0; j < length; j++) {
            char c = barcode[j];

            if (c == '?') continue;

            size_t pos = j % i;

            if (pattern[pos] == '?') {
                pattern[pos] = c;
            } else if (pattern[pos] != c) {
                valid = false;
                break;
            }
        }

        if (valid) return (uint32_t)i;
    }

    return (uint32_t)length;
}



int main(void) {
    char* input = read_input("../inputs/day4");
    if (!input) return 1;
    char** barcodes = NULL;
    char* barcode = NULL;
    for(size_t i = 0; i < strlen(input); i++){
        if(input[i] == '\n'){
            arrput(barcodes, barcode);
            barcode = NULL;
        }else{
            arrput(barcode, input[i]);
        }
    }
    if(barcode){
        arrput(barcodes, barcode);
        barcode = NULL;
    }
    uint32_t total_instructions = 0;
    for(size_t i = 0; i < arrlenu(barcodes); i++){
        total_instructions += needed_instructions(barcodes[i]);
    }
    printf("total needed instructions %d\n", total_instructions);
    char* long_barcode = NULL;
    for(size_t i = 0; i < arrlenu(barcodes); i++){
        for(size_t j = 0; j < arrlenu(barcodes[i]); j++){
            arrput(long_barcode, barcodes[i][j]);
        }
    }
    printf("total needed instructions for long barcode %d\n", needed_instructions(long_barcode));

    return 0;
}