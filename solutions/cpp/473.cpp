// 473. Matchsticks to Square
#include "common.h"
class Solution {
    vector<int> nums;
    int l;
    vector<bool> used;

    // DFS：index 当前下标，edge 当前边剩余，count 还需完成的边数
    bool dfs(int index, int edge, int count) {
        for (int i = index; i < (int)nums.size(); i++) {
            if (used[i] || edge - nums[i] < 0) {
                continue;
            }
            used[i] = true; // 对应 Python 的 used | {i}
            bool ok = false;
            if (edge - nums[i] > 0 && dfs(i + 1, edge - nums[i], count)) {
                ok = true;
            } else if ((edge - nums[i] == 0 && (count && dfs(1, l, count - 1))) || !count) {
                // 还原 Python 优先级：(A and B) or (not count)
                ok = true;
            }
            if (ok) return true;
            used[i] = false; // 回溯
        }
        return false;
    }

public:
    bool makesquare(vector<int>& nums_) {
        nums = nums_;
        int sm = accumulate(nums.begin(), nums.end(), 0);
        if ((int)nums.size() < 4 || sm % 4 != 0) return false;
        l = sm / 4;
        sort(nums.begin(), nums.end(), greater<int>()); // 降序，便于剪枝
        if (nums[0] > l) return false;
        used.assign(nums.size(), false);
        used[0] = true;
        bool a = (nums[0] == l) && dfs(1, l, 1);
        return a || dfs(1, l - nums[0], 2);
    }
};
