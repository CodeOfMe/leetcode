// 1049. Last Stone Weight II
#include "common.h"

// dp 为可达的子集和集合；每加入 a，dp |= {a + i | i in dp}。
// 最后答案 min |sumA - 2*i|。这里用 bool 数组表示可达集合，对应 Python 的 set。
int lastStoneWeightII(int* A, int ASize) {
    int sumA = 0;
    for (int i = 0; i < ASize; i++) sumA += A[i];

    bool* dp = (bool*)calloc(sumA + 1, sizeof(bool));
    dp[0] = true;
    int reachable = 0; // 当前可达和的上界，减少遍历范围
    for (int p = 0; p < ASize; p++) {
        int a = A[p];
        // 从大到小遍历，保证每个元素只用一次（等价于 dp |= {a+i} 用旧集合）
        for (int i = reachable; i >= 0; i--) {
            if (dp[i]) dp[i + a] = true;
        }
        reachable += a;
    }

    int ans = sumA;
    for (int i = 0; i <= sumA; i++) {
        if (dp[i]) {
            int d = sumA - 2 * i;
            if (d < 0) d = -d;
            if (d < ans) ans = d;
        }
    }
    free(dp);
    return ans;
}
