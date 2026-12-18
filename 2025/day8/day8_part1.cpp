#include <cmath>
#include <algorithm>
#include <cstdio>
#include <vector>
#include <unordered_map>
using namespace std;

struct point3_t{
    long long x,y,z;
    int group;
};


struct distance_t{
    long long distance;
    point3_t* point1;
    point3_t* point2;
};


int main(){
    FILE* input = fopen("day8.txt", "r");
    if(!input) {
        printf("Could not open file!");
        return -1;
    }

    unordered_map<int, vector<point3_t*>> groups = unordered_map<int, vector<point3_t*>>();
    char buffer[50];
    int n_points = 0;
    while(fgets(buffer, 50, input) != NULL) {
        long long x,y,z;
        sscanf(buffer, "%lld,%lld,%lld", &x, &y, &z);
        groups[n_points] = vector<point3_t*>({new point3_t{x, y, z, n_points}});
        ++n_points;
    }

    vector<distance_t> distances = vector<distance_t>();
    for(int i = 0; i < n_points - 1; ++i) {
        point3_t* point1 = groups[i][0];
        for(int j = i + 1; j < n_points; ++j) {
            point3_t* point2 = groups[j][0];
            distances.emplace_back((distance_t){
                (point1->x - point2->x)*(point1->x - point2->x) + (point1->y - point2->y)*(point1->y - point2->y) + (point1->z - point2->z)*(point1->z - point2->z),
                point1,
                point2
            });
        }
    }

    sort(distances.begin(), distances.end(), [](const distance_t& left, const distance_t& right){return left.distance < right.distance;});

    int nConnections = 1000, currentDistance = 0;
    while(nConnections > 0 && currentDistance < distances.size()){
        point3_t* point1 = distances[currentDistance].point1;
        point3_t* point2 = distances[currentDistance].point2;

        if(point1->group == point2->group) {
            ++currentDistance;
            --nConnections;
            continue;
        }

        int oldGroup = point2->group;
        //concatenate the groups
        groups[point1->group].insert(groups[point1->group].end(), groups[point2->group].begin(), groups[point2->group].end());
        //update the point structs with the new group
        for(int i = 0; i < groups[oldGroup].size(); ++i) groups[oldGroup][i]->group = point1->group;
        //remove the old group
        groups.erase(oldGroup);

        --nConnections;
        ++currentDistance;
    }

    vector<long long> sizes = vector<long long>();
    for(auto iterator = groups.begin(); iterator != groups.end(); iterator++) {
        sizes.emplace_back(iterator->second.size());
    }
    sort(sizes.begin(), sizes.end());

    fclose(input);
    printf("Result: %lld, from %lld, %lld and %lld\n", sizes[sizes.size() - 1] *  sizes[sizes.size() - 2] * sizes[sizes.size() - 3], sizes[sizes.size() - 1], sizes[sizes.size() - 2], sizes[sizes.size() - 3]);
    return 0;
}