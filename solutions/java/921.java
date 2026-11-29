// 921. Minimum Add to Make Parentheses Valid
import java.util.*;
class Solution {
    public int minAddToMakeValid(String S) {
        int r = 0, l = 0;            // r 需补右括号数，l 未匹配左括号数
        for (char s : S.toCharArray()) {
            if (s == '(') l++;        // 左括号入栈
            else if (l > 0) l--;      // 栈不空可匹配
            else r++;                 // 栈空遇右括号需补
        }
        return r + l;
    }
}
