// 354. Russian Doll Envelopes
import java.util.*;

class Solution {
    // 忠实还原 Python 版：按宽度升序、高度降序排序后，对高度做最长递增子序列（二分 tails）。
    public int maxEnvelopes(int[][] envelopes) {
        Arrays.sort(envelopes, (a, b) -> {
            if (a[0] != b[0]) return a[0] - b[0]; // 宽度升序
            return b[1] - a[1];                   // 高度降序
        });
        List<Integer> tails = new ArrayList<>();
        for (int[] e : envelopes) {
            int h = e[1];
            // bisect_left(tails, h)：第一个 >= h 的位置
            int lo = 0, hi = tails.size();
            while (lo < hi) {
                int m = (lo + hi) >>> 1;
                if (tails.get(m) < h) lo = m + 1; else hi = m;
            }
            if (lo == tails.size()) tails.add(h); // 更长的递增子序列
            else tails.set(lo, h);                // 替换对应位置
        }
        return tails.size();
    }
}
