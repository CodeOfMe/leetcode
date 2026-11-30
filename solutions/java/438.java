// 438. Find All Anagrams in a String
import java.util.*;
class Solution {
    // 滑动窗口：维护窗口内字符计数，与 p 的计数比较，相等即找到一个异位词起点。
    public List<Integer> findAnagrams(String s, String p) {
        List<Integer> out = new ArrayList<>();
        int n = s.length(), m = p.length();
        int[] sCounter = new int[26], pCounter = new int[26];
        // 初始窗口为 s[:m-1]
        for (int i = 0; i < m - 1 && i < n; i++) sCounter[s.charAt(i) - 'a']++;
        for (int i = 0; i < m; i++) pCounter[p.charAt(i) - 'a']++;

        for (int i = m - 1; i < n; i++) {
            sCounter[s.charAt(i) - 'a']++;
            if (Arrays.equals(sCounter, pCounter)) out.add(i - m + 1);
            // 移除窗口最左字符，保持窗口大小不变
            sCounter[s.charAt(i - m + 1) - 'a']--;
        }
        return out;
    }
}
