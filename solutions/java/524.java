// 524. Longest Word in Dictionary through Deleting
import java.util.*;

class Solution {
    // 在字典 d 中找出能由 s 删除若干字符得到的最长单词；长度相同则取字典序最小。
    public String findLongestWord(String s, List<String> d) {
        // 按 (长度降序, 字典序升序) 排序
        d.sort((x, y) -> {
            if (x.length() != y.length()) return y.length() - x.length();
            return x.compareTo(y);
        });
        // 依次检查，第一个是 s 的子序列的即为答案
        for (String w : d) {
            int i = 0;
            for (int k = 0; k < s.length() && i < w.length(); k++) {
                if (s.charAt(k) == w.charAt(i)) i++;
            }
            if (i == w.length()) return w;
        }
        return "";
    }
}
