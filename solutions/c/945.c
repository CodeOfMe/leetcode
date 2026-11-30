// 945. Minimum Increment to Make Array Unique
#include "common.h"

// 最小堆辅助：入堆
static void heap_push(int* h, int* n, int v) {
    h[(*n)++] = v;
    int i = *n - 1;
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h[p] <= h[i]) break;
        int t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
}
// 最小堆辅助：出堆顶
static int heap_pop(int* h, int* n) {
    int top = h[0];
    h[0] = h[--(*n)];
    int i = 0;
    while (1) {
        int l = 2 * i + 1, r = 2 * i + 2, s = i;
        if (l < *n && h[l] < h[s]) s = l;
        if (r < *n && h[r] < h[s]) s = r;
        if (s == i) break;
        int t = h[s]; h[s] = h[i]; h[i] = t;
        i = s;
    }
    return top;
}

// 算法思路：用堆按升序处理每个数；used 记录已占用的数；
// empty 是 [0,80000) 中未被原始数组占用的数（降序存放，末尾即最小可用空位）。
// 弹出 num 时若未占用则标记；否则从 empty 末尾找一个 >= num 的空位填补，累加移动次数。
int minIncrementForUnique(int* A, int ASize) {
    if (ASize == 0) return 0;
    const int MAXV = 80000;
    bool* inSt = (bool*)calloc(MAXV + 1, sizeof(bool));
    bool* used = (bool*)calloc(MAXV + 1, sizeof(bool));
    for (int i = 0; i < ASize; i++) if (A[i] <= MAXV) inSt[A[i]] = true;

    // empty：未被原始数组占用的数，降序存放，末尾为最小可用空位
    int* empty = (int*)malloc(sizeof(int) * MAXV);
    int ec = 0;
    for (int i = 0; i < MAXV; i++) if (!inSt[i]) empty[ec++] = i;
    for (int i = 0; i < ec / 2; i++) { int t = empty[i]; empty[i] = empty[ec - 1 - i]; empty[ec - 1 - i] = t; }
    int e = ec - 1; // 指向 empty 末尾（最小可用空位）

    // 初始化堆
    int* h = (int*)malloc(sizeof(int) * ASize);
    int hn = 0;
    for (int i = 0; i < ASize; i++) heap_push(h, &hn, A[i]);

    int move = 0;
    while (hn > 0) {
        int num = heap_pop(h, &hn);
        if (!used[num]) {
            used[num] = true;
        } else {
            while (e >= 0 && empty[e] < num) e--;
            move += empty[e] - num;
            heap_push(h, &hn, empty[e]);
            e--;
        }
    }
    free(inSt); free(used); free(empty); free(h);
    return move;
}
