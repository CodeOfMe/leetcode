// 821. Shortest Distance to a Character
import java.util.*;
class Solution {
    // 两次扫描：正向记录到左侧最近 C 的距离，反向记录到右侧最近 C 的距离，取较小者。
    public int[] shortestToChar(String S, char C) {
        int n = S.length();
        int[] res = new int[n];
        int prev = -n - 1;
        for (int i = 0; i < n; i++) {
            if (S.charAt(i) == C) prev = i;
            res[i] = i - prev;
        }
        prev = 2 * n + 1;
        for (int i = n - 1; i >= 0; i--) {
            if (S.charAt(i) == C) prev = i;
            res[i] = Math.min(res[i], prev - i);
        }
        return res;
    }
}
