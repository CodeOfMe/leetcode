// 488. Zuma Game
import java.util.*;
class Solution {
    Map<Character, Integer> c = new HashMap<>(); // Counter(hand)

    // DFS：s 当前字符串状态。返回最少步数，无法完成返回 -1
    int dfs(String s) {
        if (s.isEmpty()) return 0;
        int res = Integer.MAX_VALUE;
        int i = 0;
        while (i < s.length()) {
            int j = i + 1;
            while (j < s.length() && s.charAt(i) == s.charAt(j)) j += 1;
            int incr = 3 - (j - i);
            int have = c.getOrDefault(s.charAt(i), 0);
            if (have >= incr) {
                if (incr < 0) incr = 0;
                c.put(s.charAt(i), have - incr);
                int tep = dfs(s.substring(0, i) + s.substring(j));
                if (tep >= 0) res = Math.min(res, tep + incr);
                c.put(s.charAt(i), c.get(s.charAt(i)) + incr);
            }
            i = j;
        }
        return (res != Integer.MAX_VALUE) ? res : -1;
    }

    public int findMinStep(String board, String hand) {
        for (char ch : hand.toCharArray()) c.merge(ch, 1, Integer::sum);
        return dfs(board);
    }
}
