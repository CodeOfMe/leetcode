// 956. Tallest Billboard
import java.util.*;
class Solution {
    public int tallestBillboard(int[] rods) {
        Map<Integer, Integer> dp = new HashMap<>(); // 差值 d -> 较高一侧高度
        dp.put(0, 0);
        for (int x : rods) {
            Map<Integer, Integer> temp = new HashMap<>(dp); // 快照遍历
            for (Map.Entry<Integer, Integer> e : temp.entrySet()) {
                int d = e.getKey(), h = e.getValue();
                dp.merge(d + x, h, Math::max);          // 同侧叠加
                int d2 = Math.abs(d - x);
                dp.merge(d2, h + Math.min(d, x), Math::max); // 短侧+x
            }
        }
        return dp.getOrDefault(0, 0);
    }
}
