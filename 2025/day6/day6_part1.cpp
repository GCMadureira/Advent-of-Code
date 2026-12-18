#include <stdio.h>
#include <string.h>

long long execute(long long problem[4], char operation) {
    if(operation == '+') {
        return problem[0] + problem[1] + problem[2] + problem[3];
    }
    else if(operation == '*') {
        return problem[0] * problem[1] * problem[2] * problem[3];
    }

    return - 1;
}

int main() {
    FILE* input = fopen("day6.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }


    char buffer[5000];
    long long result = 0, temp;

    //get the problem numbers
    long long problems[3000][4];
    for(int line = 0; line < 4; ++line) {
        if(!fgets(buffer, 5000, input)) {
            printf("Error reading line %d\n", line + 1);
            return -1;
        }

        int problem_index = 0;
        char* current = buffer;
        while(sscanf(current, "%lld", &temp) == 1) {
            problems[problem_index++][line] = temp;

            current = strchr(current, ' ');
            if(current++ == NULL) break; // war crime
            while(current[0] == ' ') ++current;
        }
    }

    if(!fgets(buffer, 5000, input)) {
        printf("Error reading the signs\n");
        return -1;
    }

    //get the signs and calc
    int problem_index = 0;
    char* current = buffer;
    while(current[0] != '\n') {
        result += execute(problems[problem_index++], current[0]);

        current = strchr(current, ' ');
        if(current++ == NULL) break;
        while(current[0] == ' ') ++current;
    }
    
    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}