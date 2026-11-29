// 8. String to Integer (atoi)
import java.util.*;
class Solution {
    public int myAtoi(String s) {
        int i = 0;
        while (i < s.length() && Character.isWhitespace(s.charAt(i))) i++;  // lstrip
        int sign = 1;
        if (i < s.length() && (s.charAt(i) == '+' || s.charAt(i) == '-')) {
            if (s.charAt(i) == '-') sign = -1;
            i++;
        }
        long val = 0;
        while (i < s.length() && Character.isDigit(s.charAt(i))) {
            val = val * 10 + (s.charAt(i) - '0');
            if (sign == 1 && val > Integer.MAX_VALUE) return Integer.MAX_VALUE;
            if (sign == -1 && -val < Integer.MIN_VALUE) return Integer.MIN_VALUE;
            i++;
        }
        return (int) (sign * val);
    }
}
