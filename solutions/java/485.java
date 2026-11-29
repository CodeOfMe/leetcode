// 485. Max Consecutive Ones
import java.util.*;
class Solution {
    // cons[0] 当前最大长度，cons[1] 当前连续 1 的长度
    public int findMaxConsecutiveOnes(int[] nums) {
        int[] cons = {0, 0};
        for (int num : nums) {
            if (num == 1) {
                cons[1] += 1;
            } else {
                cons[1] = 0;
            }
            cons[0] = Math.max(cons[0], cons[1]);
        }
        return cons[0];
    }
}
