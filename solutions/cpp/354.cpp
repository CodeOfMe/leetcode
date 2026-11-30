// 354. Russian Doll Envelopes
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 版：按宽度升序、高度降序排序后，对高度做最长递增子序列（二分 tails）。
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        sort(envelopes.begin(), envelopes.end(), [](const vector<int>& a, const vector<int>& b) {
            if (a[0] != b[0]) return a[0] < b[0]; // 宽度升序
            return a[1] > b[1];                   // 高度降序
        });
        vector<int> tails;
        for (auto& e : envelopes) {
            int h = e[1];
            // bisect_left(tails, h)：第一个 >= h 的位置
            int i = (int)(lower_bound(tails.begin(), tails.end(), h) - tails.begin());
            if (i == (int)tails.size()) tails.push_back(h); // 更长的递增子序列
            else tails[i] = h;                              // 替换对应位置
        }
        return (int)tails.size();
    }
};
