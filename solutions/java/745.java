// 745. Prefix and Suffix Search
import java.util.*;
class WordFilter {
    // 前缀 -> 单词集合，后缀 -> 单词集合，单词 -> 索引
    Map<String, Set<String>> prefixes = new HashMap<>();
    Map<String, Set<String>> suffixes = new HashMap<>();
    Map<String, Integer> indexMap = new HashMap<>();

    public WordFilter(String[] words) {
        for (int i = 0; i < words.length; i++) {
            String w = words[i];
            indexMap.put(w, i);                 // 记录每个单词的索引
            prefixes.computeIfAbsent("", k -> new HashSet<>()).add(w);
            suffixes.computeIfAbsent("", k -> new HashSet<>()).add(w);
            for (int k = 1; k <= w.length(); k++) {
                prefixes.computeIfAbsent(w.substring(0, k), x -> new HashSet<>()).add(w);   // 每个前缀
                suffixes.computeIfAbsent(w.substring(w.length() - k), x -> new HashSet<>()).add(w); // 每个后缀
            }
        }
    }

    public int f(String prefix, String suffix) {
        // 取前缀集合与后缀集合的交集，返回其中最大的索引（无则 -1）
        Set<String> ps = prefixes.getOrDefault(prefix, Collections.emptySet());
        Set<String> ss = suffixes.getOrDefault(suffix, Collections.emptySet());
        int best = -1;
        for (String c : ps)
            if (ss.contains(c)) best = Math.max(best, indexMap.get(c));
        return best;
    }
}
