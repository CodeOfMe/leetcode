// 680. Valid Palindrome II
import java.util.*;
class Solution {
    // 双指针向内收缩，遇到不等时尝试删左或删右
    public boolean validPalindrome(String s) {
        return dfs(s, 0, s.length() - 1, 0);
    }

    private boolean dfs(String s, int l, int r, int cnt) {
        while (l < r && s.charAt(l) == s.charAt(r)) { l++; r--; }
        if (l >= r) return true;
        if (cnt > 0) return false;
        return dfs(s, l + 1, r, 1) || dfs(s, l, r - 1, 1);
    }
}
