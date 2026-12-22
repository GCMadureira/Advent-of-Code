/**
 * this solution ignores two possible problems:
 * 1. two consecutive edges that intersect a possible rectangle make it so that that rectangle may be wrongfully rejected
 * 2. a possible rectange that is fully outside the valid tiles would be accepted
 * 
 * while these problems could be solved (raycast the middle point and check for the parity of the intersections for problem 2),
 * I found that it worked for my input as it is now. examples that would be wrong (the numbers are the red tiles in order):
 * 
 * 1: the correct solution, the full rectangle, would be rejected
 * 1XXXX45XXXX8
 * XXXXXXXXXXXX
 * 2XXXX36XXXX7
 * 
 * 2. the full rectangle would be accepted as the solution, even though it is wrong
 * 1XXXXXXXX2
 * 56XXXXXX9X
 * XX......XX
 * X7XXXXXX8X
 * 4XXXXXXXX3
**/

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
        for(int j = i + 1; j < points.size(); ++j) {
            // calculate the top left and bottom right points of the tets rectangle to use on a rectangle intersection below
            pair<VERYLONG, VERYLONG> l1 = {min(points[i].first, points[j].first) + 1, min(points[i].second, points[j].second) + 1};
            pair<VERYLONG, VERYLONG> r1 = {max(points[i].first, points[j].first) - 1, max(points[i].second, points[j].second) - 1};
            for(int k = 0; k < points.size() - 1; ++k) {
                pair<VERYLONG, VERYLONG> l2 = {min(points[k].first, points[k + 1].first), min(points[k].second, points[k + 1].second)};
                pair<VERYLONG, VERYLONG> r2 = {max(points[k].first, points[k + 1].first), max(points[k].second, points[k + 1].second)};
                if(!(r1.first < l2.first || r2.first < l1.first || r1.second < l2.second || r2.second < l1.second)) {
                    // if the test rectangle intersects any boundary, try the next one
                    goto end;
                }
            }

            maxArea = max(CALCAREA(points[i], points[j]), maxArea);
            end:
            continue;
        }

    cout << "Result: " << maxArea << "\n";
    return 0;
}