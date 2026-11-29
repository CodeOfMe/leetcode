// 950. Reveal Cards In Increasing Order
#include "common.h"

static int cmpInt(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

int* deckRevealedIncreasing(int* deck, int deckSize, int* returnSize) {
    // 用指示器队列模拟揭示顺序：每放一张牌，弹出队首，再把新队首移到队尾
    int* sorted = (int*)malloc(sizeof(int) * deckSize);
    memcpy(sorted, deck, sizeof(int) * deckSize);
    qsort(sorted, deckSize, sizeof(int), cmpInt); // 升序的牌

    int cap = 2 * deckSize + 2;
    int* q = (int*)malloc(sizeof(int) * cap);      // 循环不需要的线性队列
    int head = 0, tail = 0;
    for (int i = 0; i < deckSize; i++) q[tail++] = i; // 指示器初值 [0..n-1]

    for (int t = 0; t < deckSize; t++) {
        deck[q[head++]] = sorted[t];            // 最小的牌放到队首指示位置
        if (tail - head > 1) {                   // 还有多于一个指示器
            q[tail++] = q[head++];               // 新队首移到队尾
        }
    }
    free(sorted); free(q);
    *returnSize = deckSize;
    return deck;
}
