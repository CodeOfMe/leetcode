// 632. Smallest Range Covering Elements from K Lists
import java.util.*;
class Solution {
    // 反复在当前各子数组末尾元素里找最大/最小，记录最大值所在下标并弹出末尾，
    // 某子数组弹空即返回 [L,R]。用 sz 记录逻辑长度，忠实还原 Python。
    public int[] smallestRange(List<List<Integer>> nums) {
        int k = nums.size();
        int[] sz = new int[k];
        for (int i = 0; i < k; i++) sz[i] = nums.get(i).size();
        int L = 0, R = 0; boolean have = false;
        while (true) {
            int mn = nums.get(0).get(sz[0] - 1), mx = mn;
            List<Integer> ind = new ArrayList<>();
            ind.add(0);
            for (int i = 1; i < k; i++) {
                int v = nums.get(i).get(sz[i] - 1);
                if (v > mx) { mx = v; ind = new ArrayList<>(); ind.add(i); }
                else if (v == mx) ind.add(i);
                else if (v < mn) mn = v;
            }
            if (!have || mx - mn <= R - L) { L = mn; R = mx; have = true; }
            for (int j : ind) {
                sz[j]--;
                if (sz[j] == 0) return new int[]{L, R};
            }
        }
    }
}
