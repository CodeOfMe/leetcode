// 1124. Longest Well-Performing Interval
import java.util.*;
class Solution {
    public int longestWPI(int[] hours) {
        int res = 0, score = 0;
        Map<Integer, Integer> seen = new HashMap<>(); // 分数 -> 首次出现的索引
        for (int i = 0; i < hours.length; i++) {
            score += hours[i] > 8 ? 1 : -1;
            if (score > 0) res = i + 1;
            seen.putIfAbsent(score, i); // setdefault
            if (seen.containsKey(score - 1))
                res = Math.max(res, i - seen.get(score - 1));
        }
        return res;
    }
}
