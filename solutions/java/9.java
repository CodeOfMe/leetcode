// 9. Palindrome Number
import java.util.*;
class Solution {
    public boolean isPalindrome(int x) {
        // 转成字符串，与反转后的字符串比较
        String s = String.valueOf(x);
        int i = 0, j = s.length() - 1;
        while (i < j) {
            if (s.charAt(i) != s.charAt(j)) return false;
            i++;
            j--;
        }
        return true;
    }
}
