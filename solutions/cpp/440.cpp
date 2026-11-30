// 440. Kth Smallest in Lexicographical Order
#include "common.h"

// 字典序第 k 小：cur 从 1 开始，统计 [cur, cur+1) 字典序前缀下的节点数 steps，
// 若 steps <= k 则跳过整个前缀 (cur+=1)，否则进入下一层 (cur*=10)。
class Solution {
public:
    int findKthNumber(int n, int k) {
        auto calSteps = [&](long long n1, long long n2) {
            long long steps = 0;
            while (n1 <= n) {
                steps += min((long long)n + 1, n2) - n1;
                n1 *= 10;
                n2 *= 10;
            }
            return steps;
        };
        long long cur = 1;
        long long kk = (long long)k - 1;
        while (kk) {
            long long steps = calSteps(cur, cur + 1);
            if (steps <= kk) { cur += 1; kk -= steps; }
            else { cur *= 10; kk -= 1; }
        }
        return (int)cur;
    }
};
