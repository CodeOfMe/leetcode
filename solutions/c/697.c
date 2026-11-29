// 697. Degree of an Array
#include "common.h"

int findShortestSubArray(int* nums, int numsSize) {
    // 用并行数组记录每个值的频率、首次出现位置，并统计出现过的不同值
    int uniq = 0;
    int* keys = (int*)malloc(sizeof(int) * numsSize);
    int* cnt = (int*)calloc(numsSize, sizeof(int));
    int* first = (int*)malloc(sizeof(int) * numsSize);
    int* last = (int*)malloc(sizeof(int) * numsSize);

    for (int i = 0; i < numsSize; i++) {
        int found = -1;
        for (int j = 0; j < uniq; j++)
            if (keys[j] == nums[i]) { found = j; break; }
        if (found < 0) {
            keys[uniq] = nums[i]; cnt[uniq] = 1; first[uniq] = i; last[uniq] = i;
            uniq++;
        } else {
            cnt[found]++; last[found] = i;
        }
    }

    int degree = 0;
    for (int j = 0; j < uniq; j++) if (cnt[j] > degree) degree = cnt[j];

    int best = INT_MAX;
    for (int j = 0; j < uniq; j++)
        if (cnt[j] == degree) {
            int len = last[j] - first[j] + 1;
            if (len < best) best = len;
        }
    free(keys); free(cnt); free(first); free(last);
    return best;
}
