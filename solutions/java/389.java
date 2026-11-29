// 389. Find the Difference
import java.util.*;
class Solution {
    // 统计 t 与 s 的字符计数差，多出来的那个字符计数为 1
    public char findTheDifference(String s, String t) {
        int[] cnt = new int[256];
        for (char c : t.toCharArray()) cnt[c]++;
        for (char c : s.toCharArray()) cnt[c]--;
        for (int i = 0; i < 256; i++)
            if (cnt[i] > 0) return (char) i;
        return '?';
    }
}
