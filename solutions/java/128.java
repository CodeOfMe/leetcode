// 128. Longest Consecutive Sequence
import java.util.*;

class Solution {
    // 用 HashSet 去重，仅从每段起点向后延伸，O(n)
    public int longestConsecutive(int[] nums) {
        Set<Integer> items = new HashSet<>();
        for (int v : nums) items.add(v);
        int res = 0;
        for (int num : items) {
            // num-1 不在集合中，说明 num 是某段连续序列的起点
            if (!items.contains(num - 1)) {
                int cur = 1;
                while (items.contains(num + 1)) {
                    num++;
                    cur++;
                }
                if (cur > res) res = cur;
            }
        }
        return res;
    }
}
