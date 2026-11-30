// 345. Reverse Vowels of a String
import java.util.*;

class Solution {
    private boolean isVowel(char c) {
        return "aeiouAEIOU".indexOf(c) >= 0;
    }

    // 只翻转字符串中元音字母的相对顺序
    public String reverseVowels(String s) {
        // 收集所有元音到 r
        StringBuilder rb = new StringBuilder();
        for (char c : s.toCharArray()) {
            if (isVowel(c)) rb.append(c);
        }
        // 遇到元音则从 r 末尾弹出替换（栈式），非元音保持
        StringBuilder out = new StringBuilder();
        int top = rb.length() - 1;
        for (char c : s.toCharArray()) {
            if (isVowel(c)) {
                out.append(rb.charAt(top--));
            } else {
                out.append(c);
            }
        }
        return out.toString();
    }
}
