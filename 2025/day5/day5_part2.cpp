#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define max(a,b) a > b ? a : b

typedef struct {
    long long first, second;
} pair;

int comp(const void* left, const void* right) {
    return ((pair*)left)->first > ((pair*)right)->first;
}

int main() {
    FILE* input = fopen("day5.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }


    pair ranges[1000];
    char buffer[50];
    long long result = 0, first, second, test;
    int ranges_size = 0;
    while(fscanf(input, "%lld-%lld", &first, &second) == 2) {
        ranges[ranges_size++] = {first, second};
    }

    // sort all the ranges according to the lowest edge
    qsort(ranges, ranges_size, sizeof(pair), comp);

    // iterate through all the sorted ranges, if the current one can be joined with the previous ranges, do it, else update the result with the count of the values in the joined range and then set the current range as the next range to be joined
    long long current_low = ranges[0].first, current_high = ranges[0].second;
    for(int i = 1; i < ranges_size; ++i) {
        if(current_low <= ranges[i].first & ranges[i].first <= current_high) {
            current_high = max(current_high, ranges[i].second);
        }
        else {
            result += current_high - current_low + 1;
            current_low = ranges[i].first;
            current_high = ranges[i].second;
        }
    }

    result += current_high - current_low + 1;
    
    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}