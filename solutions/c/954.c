// 954. Array of Doubled Pairs
#include "common.h"

// 开放寻址计数表（value -> count），处理可负数的整数键
#define CAP (1 << 20)
static int mkeys[CAP], mvals[CAP];
static char mused[CAP];
static void mreset(void) { memset(mused, 0, sizeof(mused)); }
static unsigned mhash(int k) { return (unsigned)k * 2654435761u & (CAP - 1); }
static int mget(int k) {
    unsigned i = mhash(k);
    while (mused[i]) { if (mkeys[i] == k) return mvals[i]; i = (i + 1) & (CAP - 1); }
    return 0;
}
static void madd(int k, int delta) {
    unsigned i = mhash(k);
    while (mused[i]) { if (mkeys[i] == k) { mvals[i] += delta; return; } i = (i + 1) & (CAP - 1); }
    mused[i] = 1; mkeys[i] = k; mvals[i] = delta;
}

static int absCmp(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    int ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
    if (ax != ay) return ax < ay ? -1 : 1;
    return x < y ? -1 : (x > y ? 1 : 0);
}

bool canReorderDoubled(int* A, int ASize) {
    mreset();
    for (int i = 0; i < ASize; i++) madd(A[i], 1); // 统计频率

    int* sorted = (int*)malloc(sizeof(int) * ASize);
    memcpy(sorted, A, sizeof(int) * ASize);
    qsort(sorted, ASize, sizeof(int), absCmp);      // 按绝对值排序后遍历

    for (int i = 0; i < ASize; i++) {
        int a = sorted[i];
        if (mget(a) > 0 && mget(a * 2) > 0) {       // 与 2a 配对
            madd(a, -1); madd(a * 2, -1);
        } else if (mget(a) > 0 && a % 2 == 0 && mget(a / 2) > 0) { // 与 a/2 配对
            madd(a, -1); madd(a / 2, -1);
        }
    }
    bool ok = true;
    for (int i = 0; i < ASize; i++) { if (mget(A[i]) != 0) { ok = false; break; } }
    free(sorted);
    return ok;
}
