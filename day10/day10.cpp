#include <cstdio>
#include <iostream>
#include <ostream>
#include <vector>
using namespace std;

#define VERYLONG long long
#define ABS(x) (x > 0 ? x : -x)
#define CALCAREA(p1,p2) (ABS(p1.first - p2.first) * ABS(p1.second - p2.second))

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

    VERYLONG maxArea = 0;
    for(int i = 0; i < points.size() - 1; ++i) {
        for(int j = i+1; j < points.size(); ++j) {
            maxArea = max(CALCAREA(points[i], points[j]), maxArea);
            //cout << "Calcing between " << points[i] << " and " << points[j] << ", got "<< (CALCAREA(points[i], points[j])) << " and max is now " << maxArea << "\n";
        }
    }

    cout << "Result: " << maxArea << "\n";
    return 0;
}   