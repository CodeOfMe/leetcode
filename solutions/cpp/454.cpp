// 454. 4Sum II
#include "common.h"
class Solution {
public:
    // 统计 A+B 所有两数之和的频次，再累加 -(C+D) 在其中的出现次数
    int fourSumCount(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3, vector<int>& nums4) {
        unordered_map<int,int> ab;
        for (int a : nums1) for (int b : nums2) ab[a + b]++;
        long long res = 0;
        for (int c : nums3) for (int d : nums4) {
            auto it = ab.find(-c - d);
            if (it != ab.end()) res += it->second;
        }
        return (int)res;
    }
};
