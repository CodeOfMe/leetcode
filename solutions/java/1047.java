// 1047. Remove All Adjacent Duplicates In String
import java.util.*;

class Solution {
    // 用栈去除相邻重复字符
    public String removeDuplicates(String S) {
        StringBuilder stack = new StringBuilder();
        for (char s : S.toCharArray()) {
            int len = stack.length();
            if (len > 0 && stack.charAt(len - 1) == s) stack.setLength(len - 1);
            else stack.append(s);
        }
        return stack.toString();
    }
}
