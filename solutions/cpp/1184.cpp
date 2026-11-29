// 1184. Distance Between Bus Stops
#include "common.h"
class Solution {
public:
    int distanceBetweenBusStops(vector<int>& distance, int start, int destination) {
        int a = min(start, destination), b = max(start, destination);
        int clockwise = 0, total = 0;
        for (int i = 0; i < (int)distance.size(); i++) {
            total += distance[i];
            if (i >= a && i < b) clockwise += distance[i];
        }
        return min(clockwise, total - clockwise);
    }
};
