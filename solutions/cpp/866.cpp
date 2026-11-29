// 866. Prime Palindrome
#include "common.h"
class Solution {
    // 判断一个数是否为质数
    bool isPrime(int x) {
        if (x < 2 || x % 2 == 0) return x == 2;
        int r = (int)sqrt((double)x);
        for (int i = 3; i <= r; i += 2)
            if (x % i == 0) return false;
        return true;
    }
public:
    // 求 >=N 的最小回文质数：由前半段 x 生成回文 y
    int primePalindrome(int N) {
        if (N >= 8 && N <= 11) return 11; // 特殊情况
        int len = to_string(N).size();
        int start = (int)pow(10, len / 2); // 10^(len//2)
        for (int x = start; x < 100000; x++) {
            string s = to_string(x);
            string t = s;
            t.pop_back();                 // 去掉末位
            reverse(t.begin(), t.end());  // 反转
            int y = stoi(s + t);          // 拼成回文
            if (y >= N && isPrime(y)) return y;
        }
        return -1;
    }
};
