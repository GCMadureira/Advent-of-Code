#include <cstdio>
#include <iostream>
#include <ostream>
#include <vector>
#include <cmath>
using namespace std;

// funny macros because it sounded fun at the time
#define VERYLONG long long // why not
#define CALCAREA(p1,p2) ((abs(p1.first - p2.first) + 1) * (abs(p1.second - p2.second) + 1))

ostream& operator<<(ostream& out, pair<VERYLONG, VERYLONG>& p) {
    out << "(" << p.first << "," << p.second << ")";
    return out;
}

int main() {
    FILE* input = fopen("day9.txt", "r");
    if(!input) {
        cout << "Could not open file\n";
        return -1;
    }

    vector<pair<VERYLONG, VERYLONG>> points = vector<pair<VERYLONG, VERYLONG>>();
    char buffer[20];
    while(fgets(buffer, 20, input)) {
        points.emplace_back(pair<VERYLONG, VERYLONG>());
        sscanf(buffer, "%lld,%lld", &(points.back().first), &(points.back().second));
    }

    // check all N^2/2 pairs
    VERYLONG maxArea = 0;
    for(int i = 0; i < points.size() - 1; ++i)
        for(int j = i+1; j < points.size(); ++j) 
            maxArea = max(CALCAREA(points[i], points[j]), maxArea);

    cout << "Result: " << maxArea << "\n";
    return 0;
}