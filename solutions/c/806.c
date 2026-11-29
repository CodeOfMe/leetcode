// 806. Number of Lines To Write String
#include "common.h"

// 逐字符累计宽度，超过 100 就另起一行。返回 {行数, 当前行已用宽度}。
int* numberOfLines(int* widths, int widthsSize, char* s, int* returnSize) {
    int left = 0, lines = 1;
    for (int p = 0; s[p]; p++) {
        int w = widths[s[p] - 'a'];
        if (left + w <= 100) {
            left += w;
        } else {
            lines += 1;
            left = w;
        }
    }
    int* res = (int*)malloc(sizeof(int) * 2);
    res[0] = lines; res[1] = left;
    *returnSize = 2;
    return res;
}
