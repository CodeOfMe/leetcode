// 986. Interval List Intersections
#include "common.h"

// Interval 题面类型，common.h 未定义，故在此最小定义
struct Interval { int start; int end; };

struct Interval** intervalIntersection(struct Interval** A, int ASize,
                                       struct Interval** B, int BSize,
                                       int* returnSize) {
    struct Interval** res = (struct Interval**)malloc(sizeof(struct Interval*) * (ASize + BSize));
    int i = 0, j = 0, cnt = 0;
    // 双指针遍历两个有序区间列表
    while (i < ASize && j < BSize) {
        int s = A[i]->start > B[j]->start ? A[i]->start : B[j]->start;
        int e = A[i]->end < B[j]->end ? A[i]->end : B[j]->end;
        if (s <= e) {  // 有交集才加入结果
            struct Interval* iv = (struct Interval*)malloc(sizeof(struct Interval));
            iv->start = s; iv->end = e;
            res[cnt++] = iv;
        }
        // 谁的右端点小谁后移；相等时两个都后移
        if (A[i]->end < B[j]->end) i++;
        else if (A[i]->end == B[j]->end) { i++; j++; }
        else j++;
    }
    *returnSize = cnt;
    return res;
}
