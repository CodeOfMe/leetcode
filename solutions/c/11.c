// 11. Container With Most Water
#include "common.h"

int maxArea(int* height, int heightSize) {
    int left = 0, right = heightSize - 1, mx = 0;
    while (left < right) {
        int h = height[left] < height[right] ? height[left] : height[right];
        int area = (right - left) * h;
        if (area > mx) mx = area;
        if (height[left] < height[right]) left++;
        else right--;
    }
    return mx;
}
