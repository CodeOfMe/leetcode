// 1191. K-Concatenation Maximum Sum
#include "common.h"

// Kadane 算法：最大子数组和（允许空子数组，故下界为 0）
static long long kadane(const int* arr, int n) {
    long long res = 0, cur = 0;
    for (int i = 0; i < n; i++) {
        long long num = arr[i];
        if (num > num + cur) cur = num; else cur = num + cur; // cur = max(num, num+cur)
        if (cur > res) res = cur;
    }
    return res;
}

int kConcatenationMaxSum(int* arr, int arrSize, int k) {
    const long long mod = 1000000007LL;
    if (k <= 1) {
        return (int)(kadane(arr, arrSize) % mod);
    }
    // 数组元素总和，取 max(sum, 0)
    long long sum = 0;
    for (int i = 0; i < arrSize; i++) sum += arr[i];
    if (sum < 0) sum = 0;
    // 拼接两次的数组：用两份 arr 计算 Kadane
    long long kad2 = 0, cur = 0;
    for (int rep = 0; rep < 2; rep++) {
        for (int i = 0; i < arrSize; i++) {
            long long num = arr[i];
            if (num > num + cur) cur = num; else cur = num + cur;
            if (cur > kad2) kad2 = cur;
        }
    }
    long long res = (((k - 2) % mod) * (sum % mod) + kad2) % mod;
    return (int)res;
}
