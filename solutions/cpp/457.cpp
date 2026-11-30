// 457. Circular Array Loop
#include "common.h"

class Solution {
public:
    // 忠实还原 Python 的"三遍集合传播"思路。
    // loops[i][mode] 是下标集合，mode=0 正方向、mode=1 负方向。
    // 三遍后若某 i 属于 loops[i][mode] 且不是自环(i != (i+num)%n)，则存在环。
    bool circularArrayLoop(vector<int>& nums) {
        int n = nums.size();
        vector<unordered_set<int>> pos(n), neg(n);
        auto L = [&](int mode) -> vector<unordered_set<int>>& {
            return mode == 0 ? pos : neg;
        };
        for (int loop = 0; loop < 3; loop++) {
            for (int i = 0; i < n; i++) {
                int num = nums[i];
                int mode = (num > 0) ? 0 : 1;
                int dest = (int)((((long long)i + num) % n + n) % n); // 对齐 Python 非负取模
                if (loop == 2 && L(mode)[i].count(i) && i != dest) return true;
                // dest[mode] |= 源集合为空 ? {i} : 源集合
                auto& src = L(mode)[i];
                if (src.empty()) {
                    L(mode)[dest].insert(i);
                } else {
                    auto cur = src; // 快照，避免迭代中修改 dest 影响 src
                    for (int x : cur) L(mode)[dest].insert(x);
                }
            }
        }
        return false;
    }
};
