// 995. Minimum Number of K Consecutive Bit Flips
#include "common.h"

// 用队列 q 记录每个翻转区间的结束位置；队列长度奇偶决定当前位置是否被翻转。
int minKBitFlips(int* a, int aSize, int k) {
    int* q = (int*)malloc(sizeof(int) * aSize);
    int head = 0, tail = 0;
    int res = 0;
    for (int i = 0; i < aSize; i++) {
        int len = tail - head;
        int ai = a[i];
        if ((len % 2 != 0 && ai == 1) || (len % 2 == ai && ai == 0)) {
            // 当前位需要翻转
            res += 1;
            q[tail++] = i + k - 1;
        }
        len = tail - head;
        if (len > 0 && q[head] == i) head++;
        len = tail - head;
        if (len > 0 && q[tail - 1] >= aSize) { free(q); return -1; }
    }
    free(q);
    return res;
}
