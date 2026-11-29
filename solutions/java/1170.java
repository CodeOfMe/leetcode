// 1170. Compare Strings by Frequency of the Smallest Character
import java.util.*;
class Solution {
    // f(s) = 最小字符的出现次数
    int freq(String s) {
        char minc = 'z';
        for (char c : s.toCharArray()) if (c < minc) minc = c;
        int c = 0;
        for (char ch : s.toCharArray()) if (ch == minc) c++;
        return c;
    }
    public int[] numSmallerByFrequency(String[] queries, String[] words) {
        int[] f = new int[words.length];
        for (int i = 0; i < words.length; i++) f[i] = freq(words[i]);
        Arrays.sort(f);
        int[] res = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int v = freq(queries[i]);
            // 对应 bisect(f, v)：第一个 > v 的位置
            res[i] = f.length - upperBound(f, v);
        }
        return res;
    }
    int upperBound(int[] a, int x) {
        int lo = 0, hi = a.length;
        while (lo < hi) { int m = (lo + hi) / 2; if (a[m] <= x) lo = m + 1; else hi = m; }
        return lo;
    }
}
