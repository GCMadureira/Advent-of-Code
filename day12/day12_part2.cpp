#include <stdio.h>
#include <string.h>

long long execute(long long problem[4], char operation) {
    if(operation == '+') {
        printf("Summing %lld + %lld + %lld + %lld = %lld\n\n", problem[0], problem[1], problem[2], problem[3], problem[0] + problem[1] + problem[2] + problem[3]);
        return problem[0] + problem[1] + problem[2] + problem[3];
    }
    else if(operation == '*') {
        printf("Multiplying %lld * %lld * %lld * %lld = %lld\n\n", problem[0], problem[1], problem[2], problem[3], problem[0] * problem[1] * problem[2] * problem[3]);
        return problem[0] * problem[1] * problem[2] * problem[3];
    }

    printf("Error??\n\n");
    return - 1;
}

int main() {
    FILE* input = fopen("day6.txt", "r");
    if(!input) {
        printf("Error opening the input file!\n");
        return -1;
    }

    //get the problem numbers
    char problems[5][4000];
    for(int line = 0; line < 5; ++line) {
        if(!fgets(problems[line], 4000, input)) {
            printf("Error reading line %d\n", line + 1);
            return -1;
        }
    }

    long long result = 0, temp, acc = 0;
    size_t line_size = strlen(problems[0]) - 1; //account for the \n
    char operation;
    char number[5]; number[4] = 0;
    for(int index = 0; index < line_size; ++index) {
        if(problems[0][index] == problems[1][index] && problems[1][index] == problems[2][index] && problems[2][index] == problems[3][index] && problems[3][index] == ' ') continue;
        if(problems[4][index] != ' ') {
            if(operation == '+') printf("Added %lld\n\n", acc);
            else if(operation == '*') printf("Multed %lld\n\n", acc);

            operation = problems[4][index];
            result += acc;

            if(operation == '+') acc = 0;
            else if(operation == '*') acc = 1;
        }

        //setup the number string and transform into a long long
        for(int i = 0; i < 4; ++i) number[i] = problems[i][index];
        sscanf(number, "%lld", &temp);
        printf("number: %lld\n", temp);

        if(operation == '+') acc += temp;
        else if(operation == '*') acc *= temp;
    }

    result += acc;
    
    printf("Result is: %lld\n", result);
    fclose(input);
    return 0;
}