// 67. Add Binary
import java.util.*;
class Solution {
    public String addBinary(String a, String b) {
        // 从右往左逐位相加并记录进位
        StringBuilder res = new StringBuilder();
        int i = a.length() - 1, j = b.length() - 1, carry = 0;
        while (i >= 0 || j >= 0 || carry > 0) {
            int x = i >= 0 ? a.charAt(i--) - '0' : 0;
            int y = j >= 0 ? b.charAt(j--) - '0' : 0;
            int s = x + y + carry;
            res.append((char) ('0' + s % 2));
            carry = s / 2;
        }
        return res.reverse().toString();
    }
}
