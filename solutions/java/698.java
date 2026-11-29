// 698. Partition to K Equal Sum Subsets
import java.util.*;
class Solution {
    int[] nums;
    int n, k, target;

    // 深度优先搜索：把每个数字尝试放入 k 个子集之一，配合回溯剪枝
    boolean dfs(int i, int[] sums) {
        if (i == n) return true;  // 所有数字都分配完毕
        for (int j = 0; j < k; j++) {
            if (sums[j] + nums[i] <= target) {  // 加入后不超过目标和
                sums[j] += nums[i];
                if (dfs(i + 1, sums)) return true;
                sums[j] -= nums[i];  // 回溯
            }
        }
        return false;
    }

    public boolean canPartitionKSubsets(int[] nums, int k) {
        this.nums = nums;
        this.k = k;
        Arrays.sort(nums);  // 升序后逆序使用便于剪枝
        // 反转为降序
        for (int i = 0, j = nums.length - 1; i < j; i++, j--) {
            int t = nums[i]; nums[i] = nums[j]; nums[j] = t;
        }
        int sm = 0;
        for (int v : nums) sm += v;
        if (sm % k != 0) return false;
        target = sm / k;
        n = nums.length;
        return dfs(0, new int[k]);
    }
}
