// 217. Contains Duplicate
#include "common.h"
class Solution {
public:
    // 用哈希集合模拟 Python 的 dict 判重
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> seen;
        for (int x : nums) {
            if (seen.count(x)) return true;
            seen.insert(x);
        }
        return false;
    }
};
