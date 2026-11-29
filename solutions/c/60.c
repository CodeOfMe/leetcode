// 60. Permutation Sequence
#include "common.h"

// 阶乘数系统：直接构造第 k 个排列（与 Python 枚举取第 k 个等价）
char* getPermutation(int n, int k) {
    int fact[13];
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i;
    // 可用数字列表 1..n
    int nums[13];
    for (int i = 0; i < n; i++) nums[i] = i + 1;
    int len = n;
    k -= 1;  // 转为 0 基
    char* res = (char*)malloc(sizeof(char) * (n + 1));
    for (int pos = 0; pos < n; pos++) {
        int idx = k / fact[n - 1 - pos];
        k %= fact[n - 1 - pos];
        res[pos] = '0' + nums[idx];
        for (int j = idx; j < len - 1; j++) nums[j] = nums[j + 1];  // 移除已用
        len--;
    }
    res[n] = '\0';
    return res;
}
