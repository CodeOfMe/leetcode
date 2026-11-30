// 55. Jump Game
import java.util.*;
class Solution {
    public boolean canJump(int[] nums) {
        // i 当前位置，mx 当前能到达的最大索引
        int i = 0, mx = 0, n = nums.length;
        while (i < n && i <= mx) {
            if (nums[i] + i >= n - 1) return true;
            mx = Math.max(mx, i + nums[i]);
            i += 1;
        }
        return false;
    }
}
