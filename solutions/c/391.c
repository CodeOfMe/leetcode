// 391. Perfect Rectangle
#include "common.h"

// 用开放寻址集合维护角点：每个角每出现一次就翻转（出现即删、不出现即加）。
// 完全覆盖时，最终集合恰为四个外角。面积也要等于大矩形面积。
// 关键点编码 key = y * 2^32 + x，用 long long 存。
typedef struct {
    long long key[131072];
    char used[131072];  // 0 空, 1 占用
} HashSet;

static void hs_init(HashSet* h) { memset(h->used, 0, sizeof(h->used)); }
static unsigned long long hs_hash(long long k) { return (unsigned long long)(k * 2654435761u) % 131072; }
static void hs_add(HashSet* h, long long k) {
    unsigned long long p = hs_hash(k);
    while (h->used[p] && h->key[p] != k) p = (p + 1) % 131072;
    h->used[p] = 1; h->key[p] = k;
}
static int hs_has(HashSet* h, long long k) {
    unsigned long long p = hs_hash(k);
    while (h->used[p]) { if (h->key[p] == k) return 1; p = (p + 1) % 131072; }
    return 0;
}
static void hs_del(HashSet* h, long long k) {
    unsigned long long p = hs_hash(k);
    while (h->used[p]) { if (h->key[p] == k) { h->used[p] = 0; return; } p = (p + 1) % 131072; }
}

bool isRectangleCover(int** rectangles, int rectanglesSize, int* rectanglesColSize) {
    HashSet corners; hs_init(&corners);
    int x1 = INT_MAX, y1 = INT_MAX, x2 = INT_MIN, y2 = INT_MIN;
    long long area = 0;
    for (int i = 0; i < rectanglesSize; i++) {
        int a = rectangles[i][0], b = rectangles[i][1], c = rectangles[i][2], d = rectangles[i][3];
        long long cs[4] = {((long long)b << 32) | (unsigned int)a,
                           ((long long)d << 32) | (unsigned int)a,
                           ((long long)d << 32) | (unsigned int)c,
                           ((long long)b << 32) | (unsigned int)c};
        for (int t = 0; t < 4; t++) {
            if (hs_has(&corners, cs[t])) hs_del(&corners, cs[t]);
            else hs_add(&corners, cs[t]);
        }
        if (a < x1) x1 = a;
        if (b < y1) y1 = b;
        if (c > x2) x2 = c;
        if (d > y2) y2 = d;
        area += (long long)(c - a) * (d - b);
    }
    long long cornersArr[4] = {((long long)y1 << 32) | (unsigned int)x1,
                               ((long long)y2 << 32) | (unsigned int)x1,
                               ((long long)y2 << 32) | (unsigned int)x2,
                               ((long long)y1 << 32) | (unsigned int)x2};
    for (int i = 0; i < 4; i++) {
        if (!hs_has(&corners, cornersArr[i])) return false;
        hs_del(&corners, cornersArr[i]);
    }
    // 余下不应有剩余角点；检查剩余是否为空
    for (int p = 0; p < 131072; p++) {
        if (corners.used[p]) return false;
    }
    return area == (long long)(x2 - x1) * (y2 - y1);
}
