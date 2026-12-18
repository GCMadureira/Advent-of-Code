#include <stdio.h>
#include <string.h>

typedef struct {
    long long first, second;
} pair;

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

    //sorting the ingredients and then iterating through the ranges once is probably more efficient, O(nlog(n) + s) vs O(n*s), im lazy tho
    while(fscanf(input, "%lld", &test) == 1) {
        for(int i = 0; i < ranges_size; ++i) {
            if(ranges[i].first <= test && test <= ranges[i].second) {
                ++result;
                break;
            }
        }
    }
    
    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}