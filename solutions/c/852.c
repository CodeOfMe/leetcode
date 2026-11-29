// 852. Peak Index in a Mountain Array
#include "common.h"

// 找到最大值对应的索引即为峰值索引
int peakIndexInMountainArray(int* arr, int arrSize) {
    int mx = arr[0], idx = 0;
    for (int i = 1; i < arrSize; i++) {
        if (arr[i] > mx) { mx = arr[i]; idx = i; }
    }
    return idx;
}
