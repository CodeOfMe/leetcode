// 1128. Number of Equivalent Domino Pairs
import java.util.*;
class Solution {
    public int numEquivDominoPairs(int[][] dominoes) {
        Map<Integer, Integer> count = new HashMap<>(); // 排序后的骨牌 -> 出现次数
        for (int[] d : dominoes) {
            int a = Math.min(d[0], d[1]), b = Math.max(d[0], d[1]);
            count.merge(a * 10 + b, 1, Integer::sum);
        }
        int res = 0;
        for (int v : count.values()) res += v * (v - 1) / 2; // 组合数 C(v,2)
        return res;
    }
}
