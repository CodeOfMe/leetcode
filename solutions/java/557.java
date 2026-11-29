// 557. Reverse Words in a String III
import java.util.*;
class Solution {
    // 按空格分词，逐词反转，空格位置保持不变
    public String reverseWords(String s) {
        int n = s.length();
        StringBuilder out = new StringBuilder();
        int j = 0; // 当前单词起始位置
        for (int i = 0; i < n; i++) {
            if (i == n - 1) {
                // 最后一个字符：处理剩余部分并反转
                for (int k = i; k >= j; k--) out.append(s.charAt(k));
                return out.toString();
            }
            if (s.charAt(i) == ' ') {
                // 遇到空格：反转当前单词，保留空格
                for (int k = i - 1; k >= j; k--) out.append(s.charAt(k));
                out.append(' ');
                j = i + 1;
            }
        }
        return out.toString();
    }
}
