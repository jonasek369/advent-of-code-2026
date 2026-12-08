#include "../aoc_helpers.h"

const uint32_t xmask = UINT32_MAX<<16;
const uint32_t ymask = UINT32_MAX>>16;


bool is_in_list(uint32_t* list, uint32_t value){
    for(size_t i = 0; i < arrlenu(list); i++){
        if(list[i] == value){
            return true;
        }
    }
    return false;
}

typedef struct {
    uint32_t i;
    uint32_t j;
    uint32_t f;
    uint32_t s;
} RotatedSquare;


void part2(char** map){
    uint32_t* trees = NULL;
    for(size_t y = 0; y < arrlenu(map); y++){
        for(size_t x = 0; x < arrlenu(map[y]); x++){
            if(map[y][x] == '#'){
                arrput(trees, x<<16 | y);
            }
        }
    }

    RotatedSquare* found = NULL;

    for(size_t i = 0; i < arrlenu(trees); i++){
        uint16_t x1 = (trees[i] & xmask)>>16;
        uint16_t y1 = (trees[i] & ymask);
        for(size_t j = i+1; j < arrlenu(trees); j++){
            uint16_t x2 = (trees[j] & xmask)>>16;
            uint16_t y2 = (trees[j] & ymask);

            uint16_t dx = x2 - x1;
            uint16_t dy = y2 - y1;

            uint16_t c1_x = x1 + x2 - dy;
            uint16_t c1_y = y1 + y2 + dx;

            uint16_t c2_x = x1 + x2 + dy;
            uint16_t c2_y = y1 + y2 - dx;

            if(c1_x % 2 || c1_y % 2 || c2_x % 2 || c2_y % 2) continue;

            uint32_t first = (c1_x / 2)<<16 | c1_y / 2;
            uint32_t second = (c2_x / 2)<<16 | c2_y / 2;

            RotatedSquare rs = {
                .i = trees[i],
                .j = trees[j],
                .f = first,
                .s = second
            };

            if(is_in_list(trees, first) && is_in_list(trees, second)){
                arrput(found, rs);
            }
        }
    }
    printf("Found rotated squares: %d\n", arrlen(found)/2);
}


int main(int argc, char** argv){
	char* input = read_input("../inputs/day3");
    if (!input) return 1;
    char** map = NULL;
    char* row = NULL;
    for(size_t i = 0; i < strlen(input); i++){
        if(input[i] == '\n'){
            arrput(map, row);
            row = NULL;
        }else{
            arrput(row, input[i]);
        }
    }
    if(row){
        arrput(map, row);
        row = NULL;
    }
    uint32_t squares = 0;
    for(size_t y = 0; y < arrlenu(map); y++){
        char* current_row = map[y];
        for(size_t x = 0; x < arrlenu(current_row); x++){
            if(current_row[x] == '#'){
                for(size_t x_right = x+1; x_right < arrlenu(current_row); x_right++){
                    if(current_row[x_right] == '#'){
                        uint32_t x_dist = x_right-x;
                        if(y+x_dist >= arrlenu(map)) continue;
                        char* base_row = map[y+x_dist];
                        if(base_row[x] == '#' && base_row[x_right] == '#') squares++;
                    }
                }
            }
        }
    }
    printf("Found squares: %d\n", squares);
    part2(map);
	return 0;
}