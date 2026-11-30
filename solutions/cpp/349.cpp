// 349. Intersection of Two Arrays
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 里 list(set(nums1) & set(nums2))：转集合求交集再转回列表。
    vector<int> intersection(vector<int>& nums1, vector<int>& nums2) {
        unordered_set<int> s1(nums1.begin(), nums1.end());
        unordered_set<int> inter;
        for (int x : nums2) {
            if (s1.count(x)) inter.insert(x);
        }
        return vector<int>(inter.begin(), inter.end());
    }
};
