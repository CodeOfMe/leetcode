// 594. Longest Harmonious Subsequence
import java.util.*;

class Solution {
    public int findLHS(int[] nums) {
        Map<Integer, Integer> dic = new HashMap<>();
        for (int num : nums) dic.merge(num, 1, Integer::sum);
        int res = 0;
        for (Map.Entry<Integer, Integer> e : dic.entrySet()) {
            int c = dic.getOrDefault(e.getKey() + 1, 0);
            if (c > 0) res = Math.max(res, e.getValue() + c);
        }
        return res;
    }
}
