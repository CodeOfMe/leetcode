// 492. Construct the Rectangle
#include "common.h"

// 从平方根出发，逐步减小宽 w，直到能整除 area，此时长 l = area / w，
// 保证 l >= w 且两者最接近。忠实还原 Python 的循环。
int* constructRectangle(int area, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;
    int l = (int)sqrt((double)area);
    int w = (int)sqrt((double)area);
    while (l * w != area) {
        if (area % w == 0) {
            l = area / w;
        } else {
            w -= 1;
        }
    }
    res[0] = l;
    res[1] = w;
    return res;
}
