// 136. Single Number
#include "common.h"
class Solution {
public:
    // 用哈希集合：遇到就加入，再次遇到则删除，最后集合剩下的就是只出现一次的数
    int singleNumber(vector<int>& nums) {
        unordered_set<int> countSet;
        for (int num : nums) {
            if (countSet.find(num) == countSet.end())
                countSet.insert(num);
            else
                countSet.erase(num);
        }
        return *countSet.begin();
    }
};
