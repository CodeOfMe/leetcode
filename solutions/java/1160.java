// 1160. Find Words That Can Be Formed with Characters
import java.util.*;
class Solution {
    public int countCharacters(String[] words, String chars) {
        int[] cc = new int[26];
        for (char c : chars.toCharArray()) cc[c - 'a']++;
        int total = 0;
        for (String w : words) {
            int[] wc = new int[26];
            for (char c : w.toCharArray()) wc[c - 'a']++;
            boolean ok = true;
            for (int k = 0; k < 26; k++) if (wc[k] > cc[k]) { ok = false; break; }
            if (ok) total += w.length();
        }
        return total;
    }
}
