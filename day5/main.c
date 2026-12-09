#include "../aoc_helpers.h"
#include <math.h>
#include <inttypes.h>

typedef enum {NONE = 0, NUMBER, MULT, DIV, REPLACE, OCT, BKSP} InterpTokenType ;


const uint32_t LEFT_MASK = UINT32_MAX<<16;
const uint32_t RIGHT_MASK = UINT32_MAX>>16;


typedef struct {
    InterpTokenType type;
    uint32_t value;
} InterpretToken;

bool is_range_number(char num){
    return num >= '0' && num <= '9';
}


InterpretToken parse_token(const char* current, size_t* increment){
    InterpretToken t = {NONE, 0};
    size_t i = 0;
    while(*(current + i) != '\0'){
        if(*(current + i) == '[' && is_range_number(*(current + i+1)) && *(current + i+2) == ']'){
            t.type = NUMBER;
            t.value = *(current + i+1) - '0';
            printf("Found Num(%d)\n", t.value);
            *increment = i+2;
            return t;
        }
        if(*(current + i) == '[' && *(current + i+1) == '*' && is_range_number(*(current+i+2)) && *(current+i+3) == ']'){
            t.type = MULT;
            t.value = *(current + i+2) - '0';
            printf("Found Mult(%d)\n", t.value);
            *increment = i+3;
            return t;
        }
        if(*(current + i) == '[' && *(current + i+1) == '/' && is_range_number(*(current+i+2)) && *(current+i+3) == ']'){
            t.type = DIV;
            t.value = *(current + i+2) - '0';
            printf("Found Div(%d)\n", t.value);
            *increment = i+3;
            return t;
        }
        if(*(current + i) == '[' && strncmp(current + i+1, "bksp", 4) == 0 && *(current + i+5) == ']'){
            t.type = BKSP;
            t.value = 0;
            printf("Found bksp\n");
            *increment = i+5;
            return t;
        }
        if(*(current + i) == '[' && strncmp(current + i+1, "oct", 3) == 0 && *(current + i+4) == ']'){
            t.type = OCT;
            t.value = 0;
            printf("Found oct\n");
            *increment = i+4;
            return t;
        }
        if(*(current + i) == '[' &&
           is_range_number(*(current+i+1)) &&
           strncmp(current + i+2, "->", 2) == 0 &&
           is_range_number(*(current + i+4)) &&
           *(current+i+5) == ']'
           ){
            t.type = REPLACE;
            uint16_t left_num = *(current+i+1) - '0';
            uint16_t right_num = *(current+i+4) - '0';
            t.value = left_num<<16 | right_num;
            printf("Found replace(%d -> %d) packet: [%d]\n", t.value>>16, t.value & RIGHT_MASK, t.value);
            *increment = i+5;
            return t;
        }
        i++;
    }
    return t;
}

static uint64_t state = 0;

void reset_state(){
    state = 0;
}


void execute_token(InterpretToken* token) {
    uint64_t previous = state;

    switch (token->type) {
        case NUMBER:
            if (state == 0)
                state = token->value;
            else
                state = state * 10 + token->value;
            break;

        case MULT:
            state *= token->value;
            break;

        case DIV:
            state /= token->value;
            break;

        case REPLACE: {
            char str_state[128];
            snprintf(str_state, sizeof(str_state), "%" PRIu64, state);

            for (int i = 0; str_state[i] != '\0'; i++) {
                if (str_state[i] - '0' == (token->value >> 16)) {
                    str_state[i] = (token->value & RIGHT_MASK) + '0';
                }
            }

            state = strtoull(str_state, NULL, 10);
            break;
        }

        case OCT: {
            char str_state[128];
            snprintf(str_state, sizeof(str_state), "%" PRIo64, state);
            state = strtoull(str_state, NULL, 10);
            break;
        }

        case BKSP:
            state /= 10;
            break;
    }

    if (state > 9999) {
        state = previous;
    }
}

typedef struct {
    uint64_t key;
    int value;
} StateEntry;

void solve(InterpretToken* tokens) {
    StateEntry* reachable = NULL;
    StateEntry* current = NULL;
    StateEntry* next = NULL;

    hmput(reachable, 0, 1);
    hmput(current, 0, 1);

    for(int step = 0; step < 3; step++){
        for(int i = 0; i < hmlen(current); i++){
            uint64_t initial = current[i].key;

            for(size_t j = 0; j < arrlenu(tokens); j++){
                state = initial;
                execute_token(&tokens[j]);

                uint64_t result = state;

                if(hmgeti(reachable, result) < 0){
                    hmput(reachable, result, 1);
                    hmput(next, result, 1);
                }
            }
        }

        hmfree(current);
        current = next;
        next = NULL;
    }

    uint64_t sum = 0;

    for(int i = 0; i < hmlen(reachable); i++){
        sum += reachable[i].key;
    }

    printf("Answer: %llu\n", (unsigned long long)sum);

    hmfree(reachable);
    hmfree(current);
}



void part2(InterpretToken* tokens) {
    bool visited[10000] = {0};
    uint16_t* queue = NULL;

    visited[0] = true;
    arrput(queue, 0);

    size_t head = 0;

    while(head < arrlenu(queue)){
        uint16_t initial = queue[head++];

        for(size_t j = 0; j < arrlenu(tokens); j++){
            state = initial;
            execute_token(&tokens[j]);

            uint64_t result = state;

            if(!visited[result]){
                visited[result] = true;
                arrput(queue, (uint16_t)result);
            }
        }
    }

    uint64_t sum = 0;
    size_t count = 0;

    for(int i = 0; i < 10000; i++){
        if(visited[i]) {
            sum += i;
            count++;
        }
    }

    printf("Answer: %llu\n", (unsigned long long)sum);

    arrfree(queue);
}




int main(void) {
    char* input = read_input("../inputs/day5");
    if (!input) return 1;
    InterpretToken* tokens = NULL;
    for(size_t i = 0; i < strlen(input); i++){
        size_t parse_increment = 0;
        if(input[i] == '['){
            arrput(tokens, parse_token(input + i, &parse_increment));
            i += --parse_increment;
        }
    }
    solve(tokens);
    part2(tokens);

    return 0;
}