// 1250. Check If It Is a Good Array
#include "common.h"

// 辗转相除求全数组 GCD；GCD 为 1 则存在整数组合使和为 1（贝祖定理）。
static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

bool isGoodArray(int* nums, int numsSize) {
    int g = 0;
    for (int i = 0; i < numsSize; i++) g = gcd(g, nums[i]);
    return g == 1;
}
