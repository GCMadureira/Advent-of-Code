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

        current += distance * (direction == 'L' ? -1 : 1);
        if(current < 0 || current >= 100) result += abs(current/100) + (current < 0 ? 1 : 0); // if the number is negative current/100 gives -1 compared to the real value
        if(current == distance * -1) --result; // in the specific case that the last position is 0, if the current is now negative, the above line will give +1 compared to the real value
        if(current == 0) ++result; // if the rotation does not overflow but instead ends up on 0

        current = current%100;
        if(current < 0) current += 100;
    }

    printf("Result is: %d\n", result);
    fclose(input);
    return 0;
}