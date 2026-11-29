// 409. Longest Palindrome
#include "common.h"
class Solution {
public:
    int longestPalindrome(string s) {
        unordered_map<char, int> cnt;
        for (char c : s) cnt[c]++;

        int even = 0;                 // 偶数次字符的总数
        vector<int> odd_big;          // 奇数次且大于 1 的次数
        int odd_small = 0;            // 只出现一次的字符个数
        for (auto& kv : cnt) {
            int v = kv.second;
            if (v % 2 == 0) even += v;
            else if (v > 1) odd_big.push_back(v);
            else odd_small++;
        }

        int out = even;
        if (odd_big.size() == 1) {
            out += odd_big[0];
        } else {
            int sum = accumulate(odd_big.begin(), odd_big.end(), 0);
            out += sum - (int)odd_big.size() + 1;
            if (odd_small == 0 && odd_big.empty()) out -= 1;
        }
        return out;
    }
};
