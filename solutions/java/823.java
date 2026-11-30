// 823. Binary Trees With Factors
import java.util.*;
class Solution {
    // 排序后 DP：trees[x] = 1 + sum(trees[f] * trees[x/f])，对每个能整除且商也在集合中的因子 f。
    // 结果对 1e9+7 取模。
    public int numFactoredBinaryTrees(int[] A) {
        Arrays.sort(A);
        final long MOD = 1000000007L;
        int n = A.length;
        Map<Long, Long> trees = new HashMap<>();
        long res = 0;
        for (int i = 0; i < n; i++) {
            long num = A[i];
            long cnt = 1; // 基础情况：单节点
            for (int j = 0; j < i; j++) {
                long f = A[j];
                if (num % f == 0 && trees.containsKey(num / f)) {
                    cnt = (cnt + trees.get(f) * trees.get(num / f)) % MOD;
                }
            }
            trees.put(num, cnt);
            res = (res + cnt) % MOD;
        }
        return (int) res;
    }
}
