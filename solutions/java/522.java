// 522. Longest Uncommon Subsequence II
import java.util.*;
class Solution {
    // 判断 s 是否为 t 的子序列
    private boolean find(String s, String t) {
        int i = 0, ls = s.length();
        if (ls == 0) return true;
        for (int k = 0; k < t.length(); k++) {
            if (t.charAt(k) == s.charAt(i)) {
                i++;
                if (i == ls) return true;
            }
        }
        return false;
    }

    // 按长度降序排序，优先检查较长的字符串；若某串只被自身包含，即为非公共子序列。
    public int findLUSlength(String[] strs) {
        String[] arr = strs.clone();
        Arrays.sort(arr, (a, b) -> Integer.compare(b.length(), a.length())); // 长度降序
        for (String s : arr) {
            int cnt = 0;
            for (String t : strs)
                if (find(s, t)) cnt++;
            if (cnt == 1) return s.length();   // 只有自身包含它
        }
        return -1;
    }
}
