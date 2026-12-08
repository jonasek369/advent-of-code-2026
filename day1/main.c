#include "../aoc_helpers.h"
#define STB_DS_IMPLEMENTATION
#include "../stb_ds.h"

typedef struct {
	uint32_t key;
	uint32_t value;
} FreqMap;


int comp(const void *a, const void *b) {
    FreqMap x = *(const FreqMap *)a;
    FreqMap y = *(const FreqMap *)b;

    // change 1 to -1 and -1 to 1 to reverse order
    if (x.value < y.value)
        return 1;
    if (x.value > y.value)
        return -1;
    return 0;
}


int main(void) {
    char* input = read_input("../inputs/day1");
    if (!input) return 1;

    FreqMap* fmap = NULL;

    size_t lIndex = 0;
    size_t rIndex = 0;

    while (input[lIndex] != '\0') {
        while (input[rIndex] != '\n' &&
               input[rIndex] != '\0') {
            rIndex++;
        }

        uint32_t val = (uint32_t)atoint64(input + lIndex, rIndex - lIndex);
        ptrdiff_t in_freq = hmgeti(fmap, val);

        if(in_freq == -1) {
            hmput(fmap, val, 1);
        }else{
            fmap[in_freq].value++;
        }

        if(input[rIndex] == '\0'){
            break;
        }

        rIndex++;
        lIndex = rIndex;
    }
    qsort(fmap, hmlen(fmap), sizeof(FreqMap), comp);

    uint32_t final = fmap[0].key * fmap[1].key * fmap[2].key;

    printf("Final key: %d\n", final);
    printf("a: %d\n", fmap[0].key);
	printf("b: %d\n", fmap[1].key);
	printf("c: %d\n", fmap[2].key);

    hmfree(fmap);

    return 0;
}