// 809. Expressive Words
import java.util.*;
class Solution {
    public int expressiveWords(String S, String[] words) {
        if (S.isEmpty()) return 0;
        List<Character> gch = new ArrayList<>();
        List<Integer> gcnt = new ArrayList<>();
        for (int i = 0, j = 0, n = S.length(); i < n; ) {
            while (j + 1 < n && S.charAt(j + 1) == S.charAt(j)) j++;
            gch.add(S.charAt(i));
            gcnt.add(j - i + 1);
            i = j = j + 1;
        }
        int res = 0;
        int glen = gch.size();
        for (String word : words) {
            int i = 0, j = 0, g = 0, m = word.length();
            while (i < m) {
                while (j + 1 < m && word.charAt(j + 1) == word.charAt(j)) j++;
                if (gch.get(g) != word.charAt(i) ||
                    (gcnt.get(g) == 2 && j - i + 1 == 1) ||
                    gcnt.get(g) < j - i + 1) break;
                i = j + 1; j = j + 1; g++;
            }
            if (g == glen) res++;
        }
        return res;
    }
}
