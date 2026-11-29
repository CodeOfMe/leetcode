// 1048. Longest String Chain
import java.util.*;

class Solution {
    Map<String, List<String>> graph = new HashMap<>();
    Map<String, Integer> memo = new HashMap<>();

    // 前驱：w 删一个字符 == w2
    private int dfs(String w) {
        if (memo.containsKey(w)) return memo.get(w);
        int best = 1;
        for (String w2 : graph.getOrDefault(w, Collections.emptyList()))
            best = Math.max(best, 1 + dfs(w2));
        memo.put(w, best);
        return best;
    }

    public int longestStrChain(String[] words) {
        Map<Integer, List<String>> byLen = new HashMap<>();
        for (String w : words)
            byLen.computeIfAbsent(w.length(), k -> new ArrayList<>()).add(w);
        for (String w1 : words)
            for (String w2 : byLen.getOrDefault(w1.length() + 1, Collections.emptyList()))
                for (int i = 0; i < w2.length(); i++)
                    if ((w2.substring(0, i) + w2.substring(i + 1)).equals(w1)) {
                        graph.computeIfAbsent(w1, k -> new ArrayList<>()).add(w2);
                        break;
                    }
        int ans = 0;
        for (String w : words) ans = Math.max(ans, dfs(w));
        return ans;
    }
}
