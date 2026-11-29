// 890. Find and Replace Pattern
import java.util.*;
class Solution {
    public List<String> findAndReplacePattern(String[] words, String pattern) {
        List<String> res = new ArrayList<>();
        for (String w : words) {
            Map<Character, Character> mp12 = new HashMap<>(), mp21 = new HashMap<>();  // 双向映射
            boolean match = true;
            for (int i = 0; i < pattern.length(); i++) {
                char c1 = w.charAt(i), c2 = pattern.charAt(i);
                if ((mp12.containsKey(c1) && mp12.get(c1) != c2) ||
                    (mp21.containsKey(c2) && mp21.get(c2) != c1)) { match = false; break; }  // 冲突
                mp12.put(c1, c2); mp21.put(c2, c1);
            }
            if (match) res.add(w);
        }
        return res;
    }
}
