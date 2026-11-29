// 698. Partition to K Equal Sum Subsets
#include "common.h"
class Solution {
public:
    vector<int> nums;
    int n, k, target;

    // 深度优先搜索：把每个数字尝试放入 k 个子集之一，配合回溯剪枝
    bool dfs(int i, vector<int>& sums) {
        if (i == n) return true;
        for (int j = 0; j < k; j++) {
            if (sums[j] + nums[i] <= target) {
                sums[j] += nums[i];
                if (dfs(i + 1, sums)) return true;
                sums[j] -= nums[i];  // 回溯
            }
        }
        return false;
    }

    bool canPartitionKSubsets(vector<int>& nums_, int k_) {
        nums = nums_;
        k = k_;
        sort(nums.begin(), nums.end(), greater<int>());  // 降序便于剪枝
        int sm = accumulate(nums.begin(), nums.end(), 0);
        if (sm % k != 0) return false;
        target = sm / k;
        n = nums.size();
        vector<int> sums(k, 0);
        return dfs(0, sums);
    }
};
