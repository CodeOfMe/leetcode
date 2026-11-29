// 1184. Distance Between Bus Stops
#include "common.h"

// 环形公交站点，比较顺时针与逆时针两条路径取较短者
int distanceBetweenBusStops(int* distance, int distanceSize, int start, int destination) {
    int a = start < destination ? start : destination;
    int b = start < destination ? destination : start;
    int clockwise = 0, total = 0;
    for (int i = 0; i < distanceSize; i++) {
        total += distance[i];
        if (i >= a && i < b) clockwise += distance[i];
    }
    int counter = total - clockwise;
    return clockwise < counter ? clockwise : counter;
}
