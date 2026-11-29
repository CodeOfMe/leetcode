// 765. Couples Holding Hands
#include "common.h"

// 贪心：遍历每对座位 (i, i+1)。若 i 处的人与其伴侣不在 i+1，
// 就把伴侣换到 i+1，并把原来 i+1 处的人放到伴侣旧位置，交换计数加一。
// index[x] 记录人 x 当前所在座位。忠实还原 Python 思路。
int minSwapsCouples(int* row, int rowSize) {
    int* index = (int*)malloc(sizeof(int) * rowSize);
    for (int i = 0; i < rowSize; i++) index[row[i]] = i;

    int res = 0;
    for (int i = 0; i + 1 < rowSize; i += 2) {
        int partner = (row[i] % 2 == 0) ? row[i] + 1 : row[i] - 1;
        if (row[i + 1] != partner) {
            int f = row[i + 1];   // 原来 i+1 处的人
            int pos = index[partner]; // 伴侣当前所在座位
            row[i + 1] = partner;
            row[pos] = f;
            index[partner] = i + 1;
            index[f] = pos;
            res += 1;
        }
    }
    free(index);
    return res;
}
