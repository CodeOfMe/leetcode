// 525. Contiguous Array
import java.util.*;

class Solution {
    // 在只含 0 和 1 的数组里，找含相同数量 0 和 1 的最长连续子数组。
    // 把 0 记为 -1、1 记为 +1，前缀和相同的两处之间 0/1 数量相等。
    public int findMaxLength(int[] nums) {
        Map<Integer, Integer> ind = new HashMap<>();
        ind.put(0, -1);   // 前缀和 -> 首次出现的下标
        int res = 0, sm = 0;
        for (int i = 0; i < nums.length; i++) {
            sm += (nums[i] == 1) ? 1 : -1;   // 遇到 1 加 1，遇到 0 减 1
            if (ind.containsKey(sm))
                res = Math.max(res, i - ind.get(sm));
            else
                ind.put(sm, i);
        }
        return res;
    }
}
