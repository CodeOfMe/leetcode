// 560. Subarray Sum Equals K
import java.util.*;
class Solution {
    // 前缀和 + 哈希计数：统计 sm - k 出现过的次数即为满足条件的子数组数
    public int subarraySum(int[] nums, int k) {
        Map<Integer, Integer> sums = new HashMap<>();
        int res = 0, sm = 0;
        for (int i = 0; i < nums.length; i++) {
            sums.put(sm, sums.getOrDefault(sm, 0) + 1); // 记录当前前缀和出现次数
            sm += nums[i];
            if (sums.containsKey(sm - k)) res += sums.get(sm - k);
        }
        return res;
    }
}
