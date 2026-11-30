// 846. A Hand of Straights
#include "common.h"

// 贪心：排序后，每次以剩余最小牌为基数 base，尝试各扣掉一张 base..base+W-1。
// 用 (value,count) 唯一表实现，按升序处理每个仍有剩余的值。
static int cmp_int(const void* a, const void* b) {
    return (*(const int*)a) - (*(const int*)b);
}

bool isNStraightHand(int* hand, int handSize, int W) {
    if (handSize % W != 0) return false;
    qsort(hand, handSize, sizeof(int), cmp_int);

    // 构建唯一值与计数
    int vals[10000];
    int cnts[10000];
    int n = 0;
    for (int i = 0; i < handSize; i++) {
        if (n > 0 && vals[n - 1] == hand[i]) cnts[n - 1]++;
        else { vals[n] = hand[i]; cnts[n] = 1; n++; }
    }

    // 按升序，对每个仍有剩余的值 v 作为一组起点
    for (int i = 0; i < n; i++) {
        int c = cnts[i];
        if (c == 0) continue;
        int base = vals[i];
        for (int k = 0; k < W; k++) {
            int target = base + k;
            // 二分查找 target
            int lo = i, hi = n - 1, pos = -1;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                if (vals[mid] == target) { pos = mid; break; }
                else if (vals[mid] < target) lo = mid + 1;
                else hi = mid - 1;
            }
            if (pos < 0 || cnts[pos] < c) return false;
            cnts[pos] -= c;
        }
    }
    return true;
}
