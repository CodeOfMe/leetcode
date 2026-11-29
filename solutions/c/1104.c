// 1104. Path In Zigzag Labelled Binary Tree
#include "common.h"

// 利用之字形标号规律逐层上推父节点
int* pathInZigZagTree(int label, int* returnSize) {
    int tmp[32];
    int cnt = 0;
    tmp[cnt++] = label;
    while (label != 1) {
        // 当前层数 d：满足 2^d <= label < 2^(d+1)
        int d = (int)(log2((double)label));
        while ((1 << (d + 1)) <= label) d++;   // 修正浮点误差
        while ((1 << d) > label) d--;
        // 镜像偏移：把反向层标号映射回正向
        int offset = (1 << (d + 1)) - label - 1;
        label = ((1 << d) + offset) / 2;
        tmp[cnt++] = label;
    }
    int* res = (int*)malloc(sizeof(int) * cnt);
    for (int i = 0; i < cnt; i++) res[i] = tmp[cnt - 1 - i];
    *returnSize = cnt;
    return res;
}
