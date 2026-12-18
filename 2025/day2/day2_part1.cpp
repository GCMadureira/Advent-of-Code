#include <iostream>
#include <stdio.h>
#include <string.h>
using namespace std;

long long get_invalid_ranges(char* buffer) {
    long long lower, higher, result = 0;
    if(sscanf(buffer, "%lld-%lld", &lower, &higher) != 2) {
        printf("Error reading range: %s\n", buffer);
        return -1;
    }

    for(long long i = lower; i <= higher; ++i) {
        char num[20]; sprintf(num, "%lld", i);
        size_t num_len = strlen(num);

        if(num_len%2 != 0) continue;

        int is_invalid = 0;
        for(int j = 0; j < num_len/2; ++j) {
            if(num[j] != num[num_len/2 + j]) {
                is_invalid = 1;
                break;
            }
        }

        if(is_invalid == 0) result += i;
    }
    return result;
}

int main() {
    FILE* input = fopen("day2.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }

    long long pos = 0, result = 0;
    char buffer[100];
    char temp;
    while(fread(&temp, 1, 1, input)) {
        if(temp != ',') buffer[pos++] = temp;
        else {
            buffer[pos] = 0;
            result += get_invalid_ranges(buffer);
            pos = 0;
        }
    }

    buffer[pos] = 0;
    result += get_invalid_ranges(buffer);
    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}