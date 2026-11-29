// 710. Random Pick with Blacklist (本移植忠实还原 Python 顺序挑选逻辑)
#include "common.h"
#include <stdlib.h>

// 记录黑名单集合 forbidden、总数 n、已用集合 used 与当前游标 cur
typedef struct {
    int* forbidden;
    int fSize;
    int n;
    int* used;
    int usedSize;
    int cur;
} Solution;

static bool inForbidden(Solution* s, int v) {
    for (int i = 0; i < s->fSize; i++) if (s->forbidden[i] == v) return true;
    return false;
}
static bool inUsed(Solution* s, int v) {
    for (int i = 0; i < s->usedSize; i++) if (s->used[i] == v) return true;
    return false;
}

Solution* solutionCreate(int N, int* blacklist, int blacklistSize) {
    Solution* s = (Solution*)malloc(sizeof(Solution));
    s->forbidden = (int*)malloc(sizeof(int) * (blacklistSize + 1));
    for (int i = 0; i < blacklistSize; i++) s->forbidden[i] = blacklist[i];
    s->fSize = blacklistSize;
    s->n = N;
    s->used = (int*)malloc(sizeof(int) * (N + 1));
    s->usedSize = 0;
    s->cur = 0;
    return s;
}

int solutionPick(Solution* obj) {
    while (inForbidden(obj, obj->cur)) obj->cur++;  // 跳过禁止数字
    int num;
    if (obj->cur < obj->n) {
        num = obj->cur; obj->cur++;
    } else {
        num = obj->used[0]; obj->used[0] = obj->used[obj->usedSize - 1]; obj->usedSize--;  // 取已用集合之一
    }
    if (!inUsed(obj, num)) obj->used[obj->usedSize++] = num;  // 加入已用集合
    return num;
}

void solutionFree(Solution* obj) { free(obj->forbidden); free(obj->used); free(obj); }
