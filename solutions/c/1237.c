// 1237. Find Positive Integer Solution for a Given Equation
#include "common.h"

// 自定义函数 customfunction 用函数指针表示，(x, y) -> f(x, y)
// 忠实还原 Python 的暴力枚举：对所有 (i, j) 1..z 检查 f(i, j) == z
int** getSquare(int (*customfunction)(int, int), int z, int* returnSize, int** returnColumnSizes) {
    int** out = (int**)malloc(sizeof(int*) * z * z);
    int cnt = 0;
    for (int i = 1; i <= z; i++) {
        for (int j = 1; j <= z; j++) {
            if (customfunction(i, j) == z) {
                out[cnt] = (int*)malloc(sizeof(int) * 2);
                out[cnt][0] = i; out[cnt][1] = j;
                cnt++;
            }
        }
    }
    *returnSize = cnt;
    *returnColumnSizes = (int*)malloc(sizeof(int) * (cnt > 0 ? cnt : 1));
    for (int i = 0; i < cnt; i++) (*returnColumnSizes)[i] = 2;
    return out;
}
