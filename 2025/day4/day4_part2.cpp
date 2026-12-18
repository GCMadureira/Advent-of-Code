#include <iostream>
#include <stdio.h>
#include <string.h>
using namespace std;

#define LINE_SIZE 139
#define NUM_LINES 139

int reachable(char* matrix, int line, int column) {
    int pos = line * (LINE_SIZE + 2) + column;
    if((matrix[pos - (LINE_SIZE + 2) - 1] == '@') + (matrix[pos - (LINE_SIZE + 2)] == '@') + (matrix[pos - (LINE_SIZE + 2) + 1] == '@')
         + (matrix[pos - 1] == '@')                   +                                          (matrix[pos + 1] == '@')
         + (matrix[pos + (LINE_SIZE + 2) - 1] == '@') + (matrix[pos + (LINE_SIZE + 2)] == '@') + (matrix[pos + (LINE_SIZE + 2) + 1] == '@') < 4) {
        
        matrix[pos] = '.';
        return 1;
    }

    return 0;
}

int main() {
    FILE* input = fopen("day4.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }

    char buffer[150];
    long long result = 0;
    // setup the matrix
    char matrix[NUM_LINES + 2][LINE_SIZE + 2]; // pad the puzzle to facilitate the calculations
    for(int l = 0; l < NUM_LINES + 2; ++l) for(int c = 0; c < LINE_SIZE + 2; ++c) matrix[l][c] = '.';

    for(int line = 1; line < NUM_LINES + 1; ++line) {
        if(!fgets(buffer, 150, input)) {
            printf("Could not read line %d\n", line);
            continue;
        }

        for(int col = 1; col < LINE_SIZE + 1; ++col) matrix[line][col] = buffer[col - 1];
    }

    long removed = 1;
    while(removed > 0) { //not that efficient but who cares O(n^4) for the win
        removed = 0;
        for(int line = 1; line < NUM_LINES + 1; ++line) {
            for(int col = 1; col < LINE_SIZE + 1; ++col) {
                //it works and im too lazy to think of a better solution
                if(matrix[line][col] == '@' && reachable((char*)matrix, line, col)) {
                    ++result;
                    ++removed;
                }
            }
        }
    }

    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}