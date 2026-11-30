// 632. Smallest Range Covering Elements from K Lists
#include "common.h"

class Solution {
public:
    // 反复在当前各子数组末尾元素里找最大/最小，记录最大值所在下标并弹出它们末尾，
    // 某个子数组弹空即返回 [L,R]。忠实还原 Python。
    vector<int> smallestRange(vector<vector<int>>& nums) {
        int k = (int)nums.size();
        vector<int> sz(k);
        for (int i = 0; i < k; i++) sz[i] = (int)nums[i].size();
        int L = 0, R = 0; bool have = false;
        while (true) {
            int mn = nums[0][sz[0] - 1], mx = mn;
            vector<int> ind{0};
            for (int i = 1; i < k; i++) {
                int v = nums[i][sz[i] - 1];
                if (v > mx) { mx = v; ind = {i}; }
                else if (v == mx) ind.push_back(i);
                else if (v < mn) mn = v;
            }
            if (!have || mx - mn <= R - L) { L = mn; R = mx; have = true; }
            for (int j : ind) {
                sz[j]--;
                if (sz[j] == 0) return {L, R};
            }
        }
    }
};
