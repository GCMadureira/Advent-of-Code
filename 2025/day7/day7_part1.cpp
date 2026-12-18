#include <stdio.h>
#include <string.h>

int main() {
    FILE* input = fopen("day7.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }

    char buffer[200];
    long long result = 0;

    int _beams[200], _new_beams[200]; // i love commiting C crimes
    int* beams = (int*)_beams, *new_beams = (int*)_new_beams;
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
            if(buffer[i] == '^' && beams[i] == 1) {
                ++result;
                if(i != 0) new_beams[i - 1] = 1;
                if(i != line_size - 1) new_beams[i + 1] = 1;
            }
            else if(beams[i] == 1) new_beams[i] = 1;
        }

        int* temp = beams;
        beams = new_beams;
        new_beams = temp;
    }

    
    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}