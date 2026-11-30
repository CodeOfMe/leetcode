// 306. Additive Number
import java.util.*;

class Solution {
    // 枚举前两个数 (s1=num[:i], s2=num[i:j])，其余交给 DFS 校验加法序列。
    // 跳过前导零(长度>1 且以 '0' 开头)的情况，用 long 存数值。
    private long sub2ll(String s, int start, int len) {
        long v = 0;
        for (int k = 0; k < len; k++) v = v * 10 + (s.charAt(start + k) - '0');
        return v;
    }

    private int numdigits(long x) {
        int d = 1;
        while (x >= 10) { x /= 10; d++; }
        return d;
    }

    private boolean dfs(String num, int len, long pre1, long pre2, int i) {
        if (i == len) return true;
        long sm = pre1 + pre2;
        int l = numdigits(sm);
        if (len - i < l) return false;
        long nw = Long.parseLong(num.substring(i, i + l));
        return nw == sm && dfs(num, len, pre2, nw, i + l);
    }

    public boolean isAdditiveNumber(String num) {
        int len = num.length();
        for (int i = 1; i <= len - 2; i++) {
            if (num.charAt(0) == '0' && i > 1) break;
            long p1 = sub2ll(num, 0, i);
            for (int j = i + 1; j <= len - 1; j++) {
                if (num.charAt(i) == '0' && (j - i) > 1) break;
                long p2 = sub2ll(num, i, j - i);
                if (dfs(num, len, p1, p2, j)) return true;
            }
        }
        return false;
    }
}
