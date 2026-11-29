// 902. Numbers At Most N Given Digit Set
import java.util.*;
class Solution {
    public int atMostNGivenDigitSet(String[] D, int N) {
        String s = String.valueOf(N);            // str(N)
        int l = s.length(), d = D.length, cnt = 0;
        for (int i = 1; i < l; i++) {            // 位数严格小于 N 的组合
            int p = 1; for (int k = 0; k < i; k++) p *= d;
            cnt += p;
        }
        for (int i = 0; i < l; i++) {
            int less = 0;                        // D 中比 s[i] 小的数字个数
            for (String x : D) if (x.charAt(0) < s.charAt(i)) less++;
            int p = 1; for (int k = 0; k < l - i - 1; k++) p *= d;
            cnt += less * p;                     // 该位取更小数字
            boolean inD = false;
            for (String x : D) if (x.charAt(0) == s.charAt(i)) inD = true;
            if (!inD) break;                     // 无法匹配则停止
            if (i == l - 1) cnt += 1;            // 完全等于 N
        }
        return cnt;
    }
}
