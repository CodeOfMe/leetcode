// 506. Relative Ranks
import java.util.*;
class Solution {
    public String[] findRelativeRanks(int[] score) {
        // 按分数从大到小排序，前三名奖牌，其余为名次；再按原顺序输出。
        int n = score.length;
        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) order[i] = i;
        Arrays.sort(order, (a, b) -> score[b] - score[a]);

        String[] res = new String[n];
        for (int i = 0; i < n; i++) {
            int idx = order[i];
            if (i == 0) res[idx] = "Gold Medal";
            else if (i == 1) res[idx] = "Silver Medal";
            else if (i == 2) res[idx] = "Bronze Medal";
            else res[idx] = String.valueOf(i + 1);
        }
        return res;
    }
}
