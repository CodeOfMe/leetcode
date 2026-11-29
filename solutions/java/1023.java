// 1023. Camelcase Matching
import java.util.*;
class Solution {
    // 双指针：query 字符依次去匹配 pattern。
    // 匹配上就前进；没匹配上但是大写字母说明多了一个大写，标记为不可能。
    public List<Boolean> camelMatch(String[] queries, String pattern) {
        List<Boolean> res = new ArrayList<>();
        int plen = pattern.length();
        for (String w : queries) {
            int j = 0;
            for (int k = 0; k < w.length(); k++) {
                char c = w.charAt(k);
                if (j < plen && c == pattern.charAt(j)) {
                    j += 1;
                } else if (c >= 'A' && c <= 'Z') {
                    // 多余的大写字母，永不匹配
                    j = plen + 1;
                }
            }
            res.add(j == plen);
        }
        return res;
    }
}
