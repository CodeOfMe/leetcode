// 494. Target Sum
import java.util.*;
class Solution {
    public int findTargetSumWays(int[] nums, int target) {
        // 字典 {当前和: 方案数}，逐元素向 +/- 两个方向转移，最终取和为 0 的方案数。
        Map<Integer, Integer> d = new HashMap<>();
        d.put(target, 1);
        for (int x : nums) {
            Map<Integer, Integer> nd = new HashMap<>();
            for (Map.Entry<Integer, Integer> e : d.entrySet()) {
                nd.merge(e.getKey() + x, e.getValue(), Integer::sum);
                nd.merge(e.getKey() - x, e.getValue(), Integer::sum);
            }
            d = nd;
        }
        return d.getOrDefault(0, 0);
    }
}
