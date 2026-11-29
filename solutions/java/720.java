// 720. Longest Word in Dictionary
import java.util.*;
class Solution {
    // 给定字符串列表，找出由列表中的有效前缀组成的最长字符串。
    // 按 (-长度, 字典序) 排序后，检查每个词的所有真前缀是否都在集合中。
    public String longestWord(String[] words) {
        Set<String> wordSet = new HashSet<>(Arrays.asList(words));
        Arrays.sort(words, (a, b) -> {
            if (a.length() != b.length()) return b.length() - a.length(); // 长度降序
            return a.compareTo(b); // 字典序升序
        });
        for (String w : words) {
            boolean ok = true;
            // 检查 w 的所有真前缀是否都在集合中
            for (int i = 1; i < w.length(); i++) {
                if (!wordSet.contains(w.substring(0, i))) { ok = false; break; }
            }
            if (ok) return w;
        }
        return "";
    }
}
