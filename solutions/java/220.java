// 220. Contains Duplicate III
import java.util.*;
class Solution {
    // 桶哈希：桶宽为 t+1，检查当前桶与相邻桶内是否存在差值 <= t 的元素
    public boolean containsNearbyAlmostDuplicate(int[] nums, int k, int t) {
        if (t < 0) return false;
        Map<Long, Long> d = new HashMap<>(); // 桶号 -> 桶内数值
        long w = (long) t + 1;
        for (int i = 0; i < nums.length; i++) {
            long x = nums[i];
            long m = Math.floorDiv(x, w); // 对齐 Python 的向下取整
            if (d.containsKey(m)
                    || (d.containsKey(m - 1) && x - d.get(m - 1) <= t)
                    || (d.containsKey(m + 1) && d.get(m + 1) - x <= t)) {
                return true;
            }
            d.put(m, x);
            if (i >= k) {
                long old = Math.floorDiv((long) nums[i - k], w);
                d.remove(old);
            }
        }
        return false;
    }
}
