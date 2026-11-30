// 424. 替换后的最长重复字符
import java.util.*;
class Solution {
    public int characterReplacement(String s, int k) {
        int n = s.length();
        // 初始化计数数组、起始位置和结束位置
        int[] dic = new int[26];
        int start = 0, end = 0;
        for (end = 1; end <= n; end++) {
            dic[s.charAt(end - 1) - 'A'] += 1;
            // 求当前窗口中出现次数最多的字符的计数
            int mx = 0;
            for (int i = 0; i < 26; i++) mx = Math.max(mx, dic[i]);
            // 如果当前窗口需要替换的字符数超过 k，则缩小窗口
            if (end - start - mx > k) {
                dic[s.charAt(start) - 'A'] -= 1;
                start += 1;
            }
        }
        // 结束位置减去起始位置即为最大长度
        return end - start;
    }
}
