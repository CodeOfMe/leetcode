// 575. Distribute Candies
#include "common.h"

static int cmp_int(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int distributeCandies(int* candyType, int candyTypeSize) {
    // 计算唯一糖果种类数
    int* tmp = (int*)malloc(sizeof(int) * (size_t)candyTypeSize);
    memcpy(tmp, candyType, sizeof(int) * (size_t)candyTypeSize);
    qsort(tmp, (size_t)candyTypeSize, sizeof(int), cmp_int);
    int unique_candies = 0;
    for (int i = 0; i < candyTypeSize; i++) {
        if (i == 0 || tmp[i] != tmp[i - 1]) unique_candies++;
    }
    free(tmp);

    // 种类数不超过一半就全拿，否则最多只能拿一半
    int half = candyTypeSize / 2;
    return unique_candies <= half ? unique_candies : half;
}
