// 1249. Minimum Remove to Make Valid Parentheses
import java.util.*;
class Solution {
    // 两遍扫描：第一遍正序丢多余右括号，第二遍对反转串丢多余左括号；每遍后反转结果
    public String minRemoveToMakeValid(String s) {
        char l = '(', r = ')';
        for (int pass = 0; pass < 2; pass++) {
            StringBuilder res = new StringBuilder();
            int b = 0;
            for (int i = 0; i < s.length(); i++) {
                char c = s.charAt(i);
                if (c == r && b <= 0) continue;
                if (c == l) b++;
                if (c == r) b--;
                res.append(c);
            }
            s = res.reverse().toString();
            char tmp = l; l = r; r = tmp;
        }
        return s;
    }
}
