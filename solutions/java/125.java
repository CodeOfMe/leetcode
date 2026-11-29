// 125. Valid Palindrome
import java.util.*;

class Solution {
    // 只保留字母与数字并转小写后，判断是否回文
    public boolean isPalindrome(String s) {
        StringBuilder t = new StringBuilder();
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (Character.isLetterOrDigit(c)) t.append(Character.toLowerCase(c));
        }
        int i = 0, j = t.length() - 1;
        while (i < j) {
            if (t.charAt(i) != t.charAt(j)) return false;
            i++;
            j--;
        }
        return true;
    }
}
