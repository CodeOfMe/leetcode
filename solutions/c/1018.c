// 1018. Binary Prefix Divisible By 5
#include "common.h"

// 逐个前缀判断能否被 5 整除，结果复用数组 A 并以 returnSize 返回长度。
// LeetCode 该题签名用 bool*，这里用 int* 返回数组承载 0/1。
bool* prefixesDivBy5(int* A, int ASize, int* returnSize) {
    bool* res = (bool*)malloc(sizeof(bool) * ASize);
    int num = 0;
    for (int i = 0; i < ASize; i++) {
        num = ((num << 1) + A[i]) % 5; // 只保留 mod 5，避免溢出，等价于完整数值 mod 5
        res[i] = (num % 5 == 0);
    }
    *returnSize = ASize;
    return res;
}
