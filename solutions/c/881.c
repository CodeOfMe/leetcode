// 881. Boats to Rescue People
#include "common.h"

// 按重量升序排序，供双指针配对使用
static int cmpInt(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int numRescueBoats(int* people, int peopleSize, int limit) {
    // 对人员重量排序，使轻的和重的可以配对或单独乘坐
    qsort(people, peopleSize, sizeof(int), cmpInt);

    int l = 0, r = peopleSize - 1, cnt = 0;
    // 双指针向中间靠拢
    while (l <= r) {
        if (l != r && people[l] + people[r] > limit) {
            // 最轻与最重之和超限，重的人单独一艘船
            r -= 1;
        } else {
            // 否则两人同乘一艘
            l += 1;
            r -= 1;
        }
        cnt += 1;
    }
    return cnt;
}
