#include "../aoc_helpers.h"

static uint32_t field_index = 0;


char get_next_field(){
	const char waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
	return waypoints[++field_index % sizeof(waypoints)];
}


int comp(const void *a, const void *b) {
    char x = *(const char *)a;
    char y = *(const char *)b;

    int xpos = 0;
    int ypos = 0;
    const char waypoints[6] = {'o', 'y', 'g', 'b', 'v', 'r'};
    while(waypoints[xpos] != x && xpos < 6) xpos++;
    while(waypoints[ypos] != y && ypos < 6) ypos++;
    if (xpos < ypos){
    	return 1;
   	}
    if (xpos > ypos){
    	return -1;
   	}
    return 0;
}



int main(int argc, char** argv){
	char* input = read_input("../inputs/day2");
    if (!input) return 1;

    uint32_t i = 0;
    while(input[i] != '\n' && input[i] != '\0'){
    	while(get_next_field() != input[i]) {continue;}
    	i++;
    }
    printf("Steps taken: %d\n", field_index);

    qsort(input, arrlen(input)-2, sizeof(char), comp);
    field_index = 0;
    i = 0;
    while(input[i] != '\n' && input[i] != '\0'){
    	while(get_next_field() != input[i]) {continue;}
    	i++;
    }
    printf("Steps taken (longer): %d\n", field_index);
	return 0;
}