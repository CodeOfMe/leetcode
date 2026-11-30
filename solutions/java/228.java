// 228. Summary Ranges
import java.util.*;
class Solution {
    // 用 [start,end] 维护一个连续区间，断开时结算，末尾再结算一次
    public List<String> summaryRanges(int[] nums) {
        List<String> res = new ArrayList<>();
        if (nums.length == 0) return res;
        long s0 = nums[0], s1 = 0;
        boolean has1 = false;
        for (int i = 0; i < nums.length; i++) {
            long num = nums[i];
            if (i > 0 && (long) nums[i - 1] == num - 1) {
                s1 = num; has1 = true;
            } else if (i > 0) {
                res.add(has1 ? s0 + "->" + s1 : Long.toString(s0));
                s0 = num; has1 = false;
            }
            if (i == nums.length - 1) {
                res.add(has1 ? s0 + "->" + s1 : Long.toString(s0));
            }
        }
        return res;
    }
}
