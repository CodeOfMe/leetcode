// 1234. Balanced String
import java.util.*;
class Solution {
    int idx(char c) { if (c=='Q') return 0; if (c=='W') return 1; if (c=='E') return 2; return 3; }
    public int balancedString(String s) {
        int n = s.length();
        int[] total = new int[4];
        for (int k = 0; k < n; k++) total[idx(s.charAt(k))]++;
        int[] cnt = new int[4];
        for (int c = 0; c < 4; c++) { int v = total[c] - n / 4; cnt[c] = v > 0 ? v : 0; }
        int res = n, i = 0;
        for (int j = 0; j < n; j++) {
            cnt[idx(s.charAt(j))]--;
            while (i < n && cnt[idx(s.charAt(i))] < 0) { cnt[idx(s.charAt(i))]++; i++; }
            if (cnt[0] <= 0 && cnt[1] <= 0 && cnt[2] <= 0 && cnt[3] <= 0)
                res = Math.min(res, j - i + 1);
        }
        return res;
    }
}
