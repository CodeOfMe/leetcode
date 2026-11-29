// 917. Reverse Only Letters
import java.util.*;
class Solution {
    public String reverseOnlyLetters(String s) {
        // 先筛出所有字母，再遍历原串，字母位置倒序回填
        StringBuilder letters = new StringBuilder();
        for (char c : s.toCharArray()) {
            if (Character.isLetter(c)) letters.append(c);
        }
        char[] b = s.toCharArray();
        int p = letters.length() - 1;
        for (int i = 0; i < b.length; i++) {
            if (Character.isLetter(b[i])) {
                b[i] = letters.charAt(p--);
            }
        }
        return new String(b);
    }
}
