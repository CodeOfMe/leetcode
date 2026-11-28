// 312. Burst Balloons
#include "common.h"

class Solution {
public:
    int maxCoins(vector<int>& nums) {
        // Initialize the memo and the expanded array: pad 1 at both ends and remove 0s
        vector<int> v = {1};
        for (int x : nums) if (x) v.push_back(x);
        v.push_back(1);
        int n = v.size();
        memo.assign(n, vector<int>(n, -1));

        // Call DFS to enumerate all cases of bursting from the first balloon to the last
        return dfs(v, 0, n - 1);
    }

private:
    vector<vector<int>> memo;

    int dfs(vector<int>& nums, int l, int r) {
        // Base case: with only two elements there is no balloon to burst
        if (r - l == 1) return 0;

        // If the subproblem hasn't been solved, try all possible pivot points to compute and record into the memo
        if (memo[l][r] == -1) {
            int best = 0;
            for (int i = l + 1; i < r; i++)
                best = max(best, nums[l] * nums[i] * nums[r] + dfs(nums, l, i) + dfs(nums, i, r));
            memo[l][r] = best;
        }
        return memo[l][r];
    }
};
