// 65. Valid Number
import java.util.*;
class Solution {
    public boolean isNumber(String s) {
        // 首尾去空格后逐字符检查（只认小写 e）
        s = s.trim();
        boolean pointSeen = false, eSeen = false, numberSeen = false, numberAfterE = true;
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c >= '0' && c <= '9') {
                numberSeen = numberAfterE = true;
            } else if (c == '.') {
                if (eSeen || pointSeen) return false;
                pointSeen = true;
            } else if (c == 'e') {
                if (eSeen || !numberSeen) return false;
                numberAfterE = false;
                eSeen = true;
            } else if (c == '-' || c == '+') {
                if (i != 0 && s.charAt(i - 1) != 'e') return false;
            } else {
                return false;
            }
        }
        return numberSeen && numberAfterE;
    }
}
