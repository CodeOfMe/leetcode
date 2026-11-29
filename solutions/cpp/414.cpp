// 414. Third Maximum Number
#include "common.h"
class Solution {
public:
    // Python 版用 list(set(nums)) 去重，但集合遍历顺序不可复现；注释里把 s 描述为
    // 有序（末元素最大、倒数第三为第三大），故这里忠实实现为「去重 + 升序排序」。
    int thirdMax(vector<int>& nums) {
        vector<int> s = nums;
        sort(s.begin(), s.end());
        s.erase(unique(s.begin(), s.end()), s.end()); // 升序唯一数组
        // 升序时 s.back() >= s[0]，Python 里的过滤分支不会触发，保留语义
        if (s.size() >= 3) return s[s.size() - 3];
        return s.back();
    }
};
