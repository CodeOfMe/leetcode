// 523. Continuous Subarray Sum
import java.util.*;

class Solution {
    // Python 风格的取模：结果符号与除数 k 一致（floor 取模）。
    private int pymod(int a, int k) {
        int r = a % k;
        if (r != 0 && (r < 0) != (k < 0)) r += k;
        return r;
    }

    // 检查是否存在长度至少为 2 的连续子数组，其和为 k 的倍数。
    public boolean checkSubarraySum(int[] nums, int k) {
        int n = nums.length;
        // k 为 0：检查是否有两个相邻元素都为 0
        if (k == 0) {
            for (int i = 1; i < n; i++)
                if (nums[i] == 0 && nums[i - 1] == 0) return true;
            return false;
        }

        Set<Integer> mods = new HashSet<>();
        int sm = 0;
        for (int i = 0; i < n; i++) {
            int num = nums[i];
            sm = pymod(sm + num, k);   // 更新累计和对 k 取模

            // 忠实还原 Python 条件：
            // (sm in mods and num) or (i and not nums[i-1]) or (not sm and i)
            boolean cond = (mods.contains(sm) && num != 0)
                        || (i >= 1 && nums[i - 1] == 0)
                        || (sm == 0 && i >= 1);
            if (cond) return true;

            mods.add(sm);   // 将当前余数加入集合
        }
        return false;
    }
}
