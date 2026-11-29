// 930. Binary Subarrays With Sum
#include "common.h"

// 用哈希表记录前缀和出现次数，累加和为 S 的连续子数组数量
int numSubarraysWithSum(int* A, int ASize, int goal) {
    // 前缀和范围 [0, sum(A)]，用计数数组模拟 defaultdict
    int sum = 0;
    for (int i = 0; i < ASize; i++) sum += A[i];
    int* sums = (int*)calloc((sum + 1), sizeof(int));
    int res = 0, sm = 0;
    for (int i = 0; i < ASize; i++) {
        sm += A[i];
        if (sm - goal >= 0) res += sums[sm - goal];
        if (sm == goal) res += 1;
        sums[sm] += 1;
    }
    free(sums);
    return res;
}
