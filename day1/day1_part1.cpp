#include <iostream>
#include <stdio.h>
using namespace std;



int main() {
    FILE* input = fopen("day1.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }

    char buffer[10];
    char direction;
    int distance, result = 0, current = 50;
    while(fgets(buffer, 9, input)) {
        if(sscanf(buffer, "%c%d", &direction, &distance) != 2) {
            printf("Error reading line: %s\n", buffer);
            continue;
        }

        current = (current + distance * (direction == 'L' ? -1 : 1))%100;
        if(current < 0) current += 100;

        if(current == 0) ++result;
    }

    printf("Result is: %d\n", result);
    fclose(input);
    return 0;
}