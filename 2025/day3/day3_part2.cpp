#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>
using namespace std;



int main() {
    FILE* input = fopen("day3.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }

    char buffer[1000];
    long long result = 0;
    int positions[13];
    positions[0] = -1;
    while(fgets(buffer, 1000, input)) {
        size_t buf_len = strlen(buffer);
        for(int pos = 1; pos <= 12; ++pos) {
            positions[pos] = positions[pos - 1] + 1;
            for(int i = positions[pos] + 1; i < buf_len - 12 + pos - 1; ++i) {
                if(buffer[i] > buffer[positions[pos]]) positions[pos] = i;
            }

            result += (buffer[positions[pos]] - '0')*pow(10, 12 - pos);
        }
    }

    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}