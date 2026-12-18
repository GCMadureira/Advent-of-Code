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

        int is_invalid = 0; // iterate over all the possible sequence sizes
        for(int seq_size = 1; seq_size <= num_len/2; ++seq_size) {
            if(num_len%seq_size != 0) continue; // impossible ones

            is_invalid = 0; // iterate through the first seq_size digits, and compare each one with index + seq_size, index + 2seq_size; example: seq_size is 3, take the digit in position 0 and compare it to the one in position 3, 6, 9 etc; then take the one in position 1 and compare it to the ones in 4,7,10 etc; if any of these conditions is false, then this seq_size is wrong
            for(int index = 0; index < seq_size; ++index) {
                char comp = num[index];

                // comparing one digit in the sequence with the other equal positions in the recurring sequence
                for(int j = seq_size + index; j < num_len; j += seq_size) {
                    if(num[j] != comp) {
                        is_invalid = 1;
                        break;
                    }
                }

                if(is_invalid == 1) break;
            }

            if(is_invalid == 0) {
                result += i;
                break;
            }
        }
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