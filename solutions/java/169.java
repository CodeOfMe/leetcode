// 169. Majority Element
import java.util.*;

class Solution {
    // 统计每个数字出现次数，返回出现次数最多的数字（对应 Python 的 dict + max）。
    public int majorityElement(int[] nums) {
        Map<Integer, Integer> cnt = new HashMap<>();
        int best = 0, bestCount = 0;
        for (int num : nums) {
            int c = cnt.getOrDefault(num, 0) + 1;
            cnt.put(num, c);
            // 只在严格更大时更新，复现 Python max 取首个达到最大计数的键
            if (c > bestCount) {
                bestCount = c;
                best = num;
            }
        }
        return best;
    }
}
