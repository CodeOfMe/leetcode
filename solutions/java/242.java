// 242. Valid Anagram
import java.util.*;
class Solution {
    public boolean isAnagram(String s, String t) {
        // 直接比较排序后的字符串是否相等
        char[] a = s.toCharArray();
        char[] b = t.toCharArray();
        Arrays.sort(a);
        Arrays.sort(b);
        return Arrays.equals(a, b);
    }
}
