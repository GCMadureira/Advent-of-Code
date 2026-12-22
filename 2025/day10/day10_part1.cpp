#include <cstdio>
#include <iostream>
#include <ostream>
#include <vector>
#include <queue>
using namespace std;


int main() {
    FILE* input = fopen("day10.txt", "r");
    if(!input) {
        cout << "Could not open file\n";
        return -1;
    }

    long long unsigned result = 0;
    char buffer[250];
    while(fgets(buffer, 250, input)) {
        int target = 0, tempi;
        char tempc;
        vector<int> buttons;
        char* current = (char*)buffer + 1;

        // iterate through the target configuration
        int count = 0;
        while(sscanf(current, "%c", &tempc) == 1 && tempc != ']') {
            target += (tempc == '#' ? 1 : 0) << count;
            ++current; ++count;
        }

        if(target == 0) continue; // this machine is already correctly configured, everything should be off

        current += 2; // ] and space

        // iterate through all the buttons
        while(sscanf(current, "%c", &tempc) == 1 && tempc == '(') {
            ++current;
            int button = 0;
            while(sscanf(current, "%d", &tempi) == 1) {
                button |= 1 << tempi;
                current += 2; // take advantage that the button numbers are all one digit
            }

            buttons.push_back(button);
            ++current; // space
        }

        // do a BFS over the buttons
        queue<pair<int, int>> bfs; // (current configuration, highest button index)
        for(int button = 0; button < buttons.size(); ++button) bfs.push({buttons[button], button}); // one button press for each

        // each button will be pressed once, and then generate a new combination by pressing each of its following buttons, these guarantees no repetitions
        int button_presses = 0;
        while(!bfs.empty()) {
            button_presses += 1;
            int current_level_count = bfs.size();
            for(int i = 0; i < current_level_count; ++i) {
                pair<int, int> current = bfs.front(); bfs.pop();

                if(current.first == target) {
                    result += button_presses;
                    goto end;
                }

                // try to push only the next buttons to avoid repetitions
                for(int j = current.second + 1; j < buttons.size(); ++j) {
                    bfs.push({current.first ^ buttons[j], j});
                }
            }

            // this is to avoid warnings for c++23
            continue;
            end:
            break;
        }
    }

    cout << "Result: " << result << "\n";
    return 0;
}