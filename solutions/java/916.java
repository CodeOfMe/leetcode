// 916. Word Subsets
import java.util.*;
class Solution {
    public List<String> wordSubsets(String[] A, String[] B) {
        // 先求 B 中每个字母在所有单词里出现次数的最大值
        int[] need = new int[26];
        for (String b : B) {
            int[] bc = new int[26];
            for (char c : b.toCharArray()) bc[c - 'a']++;
            for (int k = 0; k < 26; k++) need[k] = Math.max(need[k], bc[k]);
        }
        List<String> res = new ArrayList<>();
        for (String a : A) {
            int[] ac = new int[26];
            for (char c : a.toCharArray()) ac[c - 'a']++;
            boolean ok = true;
            for (int k = 0; k < 26; k++) if (ac[k] < need[k]) { ok = false; break; }
            if (ok) res.add(a);
        }
        return res;
    }
}
