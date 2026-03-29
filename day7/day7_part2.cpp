#include <stdio.h>
#include <string.h>

// almost no change from part 1
int main() {
    FILE* input = fopen("day7.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }

    char buffer[200];
    long long result = 0;

    long long _beams[200], _new_beams[200]; // i love commiting C crimes
    long long* beams = (long long*)_beams, *new_beams = (long long*)_new_beams;
    fgets(buffer, 200, input);
    size_t line_size = strlen(buffer) - 1; //account for the new line
    for(int i = 0; i < line_size; ++i) {
        if(buffer[i] == 'S') beams[i] = 1;
        else beams[i] = 0;
    }
    while(fgets(buffer, 200, input)) {
        // reset the array to store the new beams
        for(int i = 0; i < line_size; ++i) new_beams[i] = 0;
        for(int i = 0; i < line_size; ++i) {
            if(buffer[i] == '^' && beams[i] > 0) {
                if(i != 0) new_beams[i - 1] += beams[i];
                if(i != line_size - 1) new_beams[i + 1] += beams[i];
            }
            else if(beams[i] > 0) new_beams[i] += beams[i];
        }

        long long* temp = beams;
        beams = new_beams;
        new_beams = temp;
    }

    for(int i = 0; i < line_size; ++i) result += beams[i];
    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}