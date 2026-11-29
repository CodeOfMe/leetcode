// 1156. Swap For Longest Repeated Character Substring
import java.util.*;
class Solution {
    public int maxRepOpt1(String text) {
        Map<Character, Integer> count = new HashMap<>();
        for (char c : text.toCharArray()) count.merge(c, 1, Integer::sum);
        // 分组 (字符, 连续长度)
        List<Character> gch = new ArrayList<>();
        List<Integer> gk = new ArrayList<>();
        int n = text.length();
        for (int i = 0; i < n; ) {
            int j = i;
            while (j < n && text.charAt(j) == text.charAt(i)) j++;
            gch.add(text.charAt(i));
            gk.add(j - i);
            i = j;
        }
        int res = 0;
        for (int i = 0; i < gch.size(); i++) {
            res = Math.max(res, Math.min(gk.get(i) + 1, count.get(gch.get(i))));
        }
        for (int i = 1; i + 1 < gch.size(); i++) {
            if (gch.get(i - 1) == gch.get(i + 1) && gk.get(i) == 1) {
                res = Math.max(res, Math.min(gk.get(i - 1) + gk.get(i + 1) + 1, count.get(gch.get(i + 1))));
            }
        }
        return res;
    }
}
