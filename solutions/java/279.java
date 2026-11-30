// 279. Perfect Squares
import java.util.*;
class Solution {
    public int numSquares(int n) {
        // 忠实还原 Python 的集合式 BFS：当前边界集合每个和加上所有平方数得到下一层，
        // 去掉已出现的值。用 HashSet 模拟集合，并只保留不超过 n 的和（剪枝）。
        if (n <= 0) return 0;
        int rootN = (int) Math.sqrt((double) n);
        while ((long) (rootN + 1) * (rootN + 1) <= n) rootN++;
        while ((long) rootN * rootN > n) rootN--;

        HashSet<Integer> coins = new HashSet<>();
        HashSet<Integer> q = new HashSet<>();
        for (int i = 1; i <= rootN; i++) { coins.add(i * i); q.add(i * i); }
        HashSet<Integer> seen = new HashSet<>(q);

        int move = 1;
        while (!q.isEmpty()) {
            if (q.contains(n)) return move;
            HashSet<Integer> nxt = new HashSet<>();
            for (int sm : q) {
                for (int c : coins) {
                    int v = sm + c;
                    if (v > n) continue;        // 超过 n 永远凑不出，剪枝
                    if (v == n) return move + 1;
                    if (!seen.contains(v)) { seen.add(v); nxt.add(v); }
                }
            }
            q = nxt;
            move++;
        }
        return move;  // 四平方和定理保证 move <= 4
    }
}
