// 624. Maximum Distance in Arrays
#include "common.h"

// 由于 C 的二维数组各列宽度不同，先把每个数组的 (first,last) 提取出来再比较。
int maxDistance(int** arrays, int arraysSize, int* arraysColSize) {
    // 提取每个数组的 (first, last)
    int* first = (int*)malloc(sizeof(int) * arraysSize);
    int* last = (int*)malloc(sizeof(int) * arraysSize);
    for (int i = 0; i < arraysSize; i++) {
        first[i] = arrays[i][0];
        last[i] = arrays[i][arraysColSize[i] - 1];
    }

    // 计算以第一个数组为基准的最大距离：
    // 取最小 first 的数组，用其余数组的最大 last 减去它
    int idxMinFirst = 0;
    for (int i = 1; i < arraysSize; i++) if (first[i] < first[idxMinFirst]) idxMinFirst = i;
    int maxLastExcl = INT_MIN;
    for (int i = 0; i < arraysSize; i++) if (i != idxMinFirst && last[i] > maxLastExcl) maxLastExcl = last[i];
    int d1 = maxLastExcl - first[idxMinFirst];

    // 计算以最后一个数组为基准的最大距离：
    // 最大 last 的数组，减去其余数组的最小 first
    int idxMaxLast = 0;
    for (int i = 1; i < arraysSize; i++) if (last[i] > last[idxMaxLast]) idxMaxLast = i;
    int minFirstExcl = INT_MAX;
    for (int i = 0; i < arraysSize; i++) if (i != idxMaxLast && first[i] < minFirstExcl) minFirstExcl = first[i];
    int d2 = last[idxMaxLast] - minFirstExcl;

    free(first);
    free(last);
    return d1 > d2 ? d1 : d2;
}
