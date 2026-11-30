// 415. Add Strings
import java.util.*;
class Solution {
    // 从低位到高位逐位相加并处理进位，等价于 Python 把字符串当数值相加后转回字符串。
    public String addStrings(String num1, String num2) {
        int i = num1.length() - 1, j = num2.length() - 1, carry = 0;
        StringBuilder sb = new StringBuilder();
        while (i >= 0 || j >= 0 || carry > 0) {
            int d = carry;
            if (i >= 0) d += num1.charAt(i--) - '0';
            if (j >= 0) d += num2.charAt(j--) - '0';
            sb.append((char) ('0' + d % 10));
            carry = d / 10;
        }
        return sb.reverse().toString();
    }
}
