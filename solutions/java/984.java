// 984. String Without AAA or BBB
import java.util.*;
class Solution {
    public String strWithout3a3b(int A, int B) {
        StringBuilder sb = new StringBuilder();
        while (A > 0 || B > 0) {
            int a, b;
            if (A >= B) {
                a = (A >= 2) ? 2 : 1;
                b = (A - a - B < 1 && B >= 2) ? 2 : (B > 0 ? 1 : 0);
                for (int i = 0; i < a; i++) sb.append('a');
                for (int i = 0; i < b; i++) sb.append('b');
            } else {
                b = (B >= 2) ? 2 : 1;
                a = (B - b - A < 1 && A >= 2) ? 2 : (A > 0 ? 1 : 0);
                for (int i = 0; i < b; i++) sb.append('b');
                for (int i = 0; i < a; i++) sb.append('a');
            }
            A -= a; B -= b;
        }
        return sb.toString();
    }
}
