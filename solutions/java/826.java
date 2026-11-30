// 826. Most Profit Assigning Work
import java.util.*;
class Solution {
    // 把 (difficulty, profit) 按难度排序，工人能力升序，双指针维护当前可得最大利润。
    public int maxProfitAssignment(int[] difficulty, int[] profit, int[] worker) {
        int n = difficulty.length;
        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) idx[i] = i;
        Arrays.sort(idx, (a, b) -> difficulty[a] - difficulty[b]);
        Arrays.sort(worker);

        int res = 0, i = 0, maxp = 0;
        for (int ability : worker) {
            while (i < n && ability >= difficulty[idx[i]]) {
                maxp = Math.max(maxp, profit[idx[i]]);
                i++;
            }
            res += maxp;
        }
        return res;
    }
}
