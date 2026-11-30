// 972. Equal Rational Numbers
import java.util.*;
class Solution {
    double parse(String s) {
        int i = s.indexOf('(');
        if (i >= 0) {
            String rep = s.substring(i + 1, s.length() - 1);
            StringBuilder sb = new StringBuilder(s.substring(0, i));
            for (int r = 0; r < 20; r++) sb.append(rep);
            s = sb.toString();
        }
        return Double.parseDouble(s.substring(0, Math.min(20, s.length())));
    }
    public boolean isRationalEqual(String s, String t) {
        return parse(s) == parse(t);
    }
}
