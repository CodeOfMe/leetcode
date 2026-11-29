// 697. Degree of an Array
import java.util.*;
class Solution {
    // 记录每个值的频率与首末位置，取频率等于度数的最小跨度
    public int findShortestSubArray(int[] nums) {
        Map<Integer, Integer> cnt = new HashMap<>();
        Map<Integer, Integer> first = new HashMap<>();
        Map<Integer, Integer> last = new HashMap<>();
        int degree = 0;
        for (int i = 0; i < nums.length; i++) {
            first.putIfAbsent(nums[i], i);
            int c = cnt.getOrDefault(nums[i], 0) + 1;
            cnt.put(nums[i], c);
            last.put(nums[i], i);
            degree = Math.max(degree, c);
        }
        int best = Integer.MAX_VALUE;
        for (Map.Entry<Integer, Integer> e : cnt.entrySet())
            if (e.getValue() == degree)
                best = Math.min(best, last.get(e.getKey()) - first.get(e.getKey()) + 1);
        return best;
    }
}
