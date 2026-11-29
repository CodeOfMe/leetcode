// 3. Longest Substring Without Repeating Characters
import java.util.*;
class Solution {
    public int lengthOfLongestSubstring(String s) {
        Map<Character, Integer> charMap = new HashMap<>(); // 字符到最近一次下标的映射
        int maxLen = 0, start = 0;                        // 最大长度与窗口起点
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            // 如果字符已出现且上次位置在窗口内，起点跳到上次位置的下一位
            if (charMap.containsKey(c) && start <= charMap.get(c)) {
                start = charMap.get(c) + 1;
            } else {
                maxLen = Math.max(maxLen, i - start + 1);
            }
            charMap.put(c, i); // 更新字符映射
        }
        return maxLen;
    }
}
