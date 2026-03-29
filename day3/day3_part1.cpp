#include <iostream>
#include <stdio.h>
#include <string.h>
using namespace std;



int main() {
    FILE* input = fopen("day3.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }

    char buffer[1000];
    long result = 0;
    int pos1 = 0, pos2 = 0;
    while(fgets(buffer, 1000, input)) {
        pos1 = 0;
        for(int i = 1; i < strlen(buffer) - 2; ++i) {
            if(buffer[i] > buffer[pos1]) pos1 = i;
        }

        pos2 = pos1 + 1;
        for(int i = pos1 + 2; i < strlen(buffer) - 1; ++i) {
            if(buffer[i] > buffer[pos2]) pos2 = i;
        }

        result += (buffer[pos1] - '0')*10 + buffer[pos2] - '0';
    }

    printf("Result is: %ld\n", result);
    fclose(input);
    return 0;
}