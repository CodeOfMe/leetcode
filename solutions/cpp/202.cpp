// 202. Happy Number
#include "common.h"

class Solution {
    // 计算每个字符（数位）的平方和
    int digitSquareSum(int n) {
        int s = 0;
        while (n > 0) {
            int d = n % 10;
            s += d * d;
            n /= 10;
        }
        return s;
    }
public:
    bool isHappy(int n) {
        // 使用集合记录已经出现过的数字，避免重复计算
        unordered_set<int> mem;
        while (n != 1) {
            n = digitSquareSum(n);
            if (mem.count(n)) return false; // 出现过，进入循环
            mem.insert(n);
        }
        return true;
    }
};
