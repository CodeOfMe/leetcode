// 30. Substring with Concatenation of All Words
import java.util.*;
class Solution {
    // 对每个起点，按单词长度切片，逐个匹配词频表，全部匹配则记录起点
    public List<Integer> findSubstring(String s, String[] words) {
        List<Integer> res = new ArrayList<>();
        if (s.isEmpty() || words.length == 0) return res;

        // 统计每个单词出现次数
        Map<String, Integer> cnt = new HashMap<>();
        for (String w : words) cnt.merge(w, 1, Integer::sum);

        int lWord = words[0].length();
        int lWords = lWord * words.length;
        int cntWords = words.length;

        for (int i = 0; i + lWords <= s.length(); i++) {
            Map<String, Integer> cur = new HashMap<>(cnt);
            int j = i;
            for (int t = 0; t < cntWords; t++) {
                String w = s.substring(j, j + lWord);
                if (cur.containsKey(w)) {
                    // 计数为 1 时移除该键，否则减一
                    if (cur.get(w) == 1) cur.remove(w);
                    else cur.put(w, cur.get(w) - 1);
                } else {
                    break;
                }
                j += lWord;
            }
            if (cur.isEmpty()) res.add(i);
        }
        return res;
    }
}
