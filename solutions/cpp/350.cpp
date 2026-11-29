// 350. Intersection of three arrays (忠实移植 python3/350.py)
// Python 用 Counter 求三对多重集交集 (1&2)+(2&3)+(1&3) 拼接
#include "common.h"
class Solution {
    // 计算 A 与 B 的多重集交集（每个元素出现 min(countA,countB) 次），追加到 out
    static void pairwise(const vector<int>& A, const vector<int>& B, vector<int>& out) {
        unordered_map<int, int> cnt;
        for (int x : A) cnt[x]++;
        for (int x : B) {
            auto it = cnt.find(x);
            if (it != cnt.end() && it->second > 0) { out.push_back(x); it->second--; }
        }
    }
public:
    vector<int> intersect(vector<int>& nums1, vector<int>& nums2, vector<int>& nums3) {
        vector<int> res;
        pairwise(nums1, nums2, res);
        pairwise(nums2, nums3, res);
        pairwise(nums1, nums3, res);
        return res;
    }
};
