#include <stdio.h>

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
    long long result = 0, first, second;
    int ranges_size = 0;
    while(fscanf(input, "%lld-%lld", &first, &second) == 2) {
        ranges[ranges_size++] = {first, second};
    }

    //sorting the ingredients and then iterating through the ranges once is probably more efficient, O(nlog(n) + s) vs O(n*s), im lazy tho
    do {
        // the first number will come in first due to fscanf's behaviour, so reutilize it and use a do...while
        for(int i = 0; i < ranges_size; ++i) {
            if(ranges[i].first <= first && first <= ranges[i].second) {
                ++result;
                break;
            }
        }
    } while(fscanf(input, "%lld", &first) == 1);
    
    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}