// 870. Advantage Shuffle
#include "common.h"

typedef struct { int val; int idx; } Pair870;
static int cmp870(const void* a, const void* b) {
    return ((const Pair870*)a)->val - ((const Pair870*)b)->val; // 升序
}

// 贪心：A 从大到小尽量大于 B 的每个值，否则留作“废牌”填充
int* advantageCount(int* A, int ASize, int* B, int BSize, int* returnSize) {
    // A 降序排序
    for (int i = 0; i < ASize; i++)
        for (int j = i + 1; j < ASize; j++)
            if (A[j] > A[i]) { int t = A[i]; A[i] = A[j]; A[j] = t; }

    int* non = (int*)malloc(sizeof(int) * ASize); // 未分配（废牌）
    int nonN = 0;
    int* res = (int*)malloc(sizeof(int) * ASize);
    for (int i = 0; i < ASize; i++) res[i] = -1; // 结果初始化为哨兵 -1

    // 将 B 按 (值, 原下标) 升序处理
    Pair870* pb = (Pair870*)malloc(sizeof(Pair870) * BSize);
    for (int i = 0; i < BSize; i++) { pb[i].val = B[i]; pb[i].idx = i; }
    qsort(pb, BSize, sizeof(Pair870), cmp870);

    int aEnd = ASize; // A 视为从尾部取最小值的“栈”，A[aEnd-1] 是最小
    for (int k = 0; k < BSize; k++) {
        int b = pb[k].val, i = pb[k].idx;
        // 把 A 中最小的、仍 <= b 的移到废牌
        while (aEnd > 0 && A[aEnd - 1] <= b) {
            non[nonN++] = A[aEnd - 1];
            aEnd--;
        }
        if (aEnd > 0) {
            res[i] = A[aEnd - 1]; // 用当前最大值压制 b
            aEnd--;
        } else {
            break; // A 用尽
        }
    }
    // 把废牌填入结果中尚未赋值的位置
    for (int i = 0; i < ASize; i++)
        if (res[i] == -1) res[i] = non[--nonN];

    free(non);
    free(pb);
    *returnSize = ASize;
    return res;
}
