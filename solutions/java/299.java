// 299. Bulls and Cows
import java.util.*;
class Solution {
    public String getHint(String secret, String guess) {
        // 两个计数器分别记录 secret/guess 中未匹配的数字，一次遍历统计 A 和 B
        int[] s = new int[10], g = new int[10];
        int a = 0, b = 0;
        for (int i = 0; i < secret.length(); i++) {
            int ds = secret.charAt(i) - '0';
            int dg = guess.charAt(i) - '0';
            if (ds == dg) { a++; continue; }
            if (s[dg] > 0) { b++; s[dg]--; g[dg]++; }
            if (g[ds] > 0) { b++; g[ds]--; s[ds]++; }
        }
        return a + "A" + b + "B";
    }
}
