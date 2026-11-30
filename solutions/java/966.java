// 966. 元音拼写检查器 (Vowel Spellchecker)
import java.util.*;

class Solution {
    // 转小写
    private String lower(String s) {
        return s.toLowerCase();
    }

    // 转小写并把元音替换为 '*'
    private String vowel(String s) {
        StringBuilder sb = new StringBuilder();
        for (char c : s.toLowerCase().toCharArray()) {
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') sb.append('*');
            else sb.append(c);
        }
        return sb.toString();
    }

    public List<String> spellchecker(String[] wordlist, String[] queries) {
        // 原始单词集合
        Set<String> st = new HashSet<>(Arrays.asList(wordlist));
        // cap: 小写 -> 原词；vow: 去元音 -> 原词（保留首个）
        Map<String, String> cap = new HashMap<>();
        Map<String, String> vow = new HashMap<>();
        for (String w : wordlist) {
            String nc = lower(w), nv = vowel(w);
            cap.putIfAbsent(nc, w);
            vow.putIfAbsent(nv, w);
        }

        List<String> ans = new ArrayList<>();
        for (String w : queries) {
            if (st.contains(w)) {
                ans.add(w);                              // 精确匹配
            } else if (cap.containsKey(lower(w))) {
                ans.add(cap.get(lower(w)));             // 大小写匹配
            } else if (vow.containsKey(vowel(w))) {
                ans.add(vow.get(vowel(w)));             // 元音匹配
            } else {
                ans.add("");                            // 未找到
            }
        }
        return ans;
    }
}
