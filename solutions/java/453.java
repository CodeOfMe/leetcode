// 453. Minimum Moves to Equal Array Elements
import java.util.*;
class Solution {
    // 总和减去最小值的 n 倍即为解（用 long 防溢出）
    public int minMoves(int[] nums) {
        long sum = 0;
        int mn = nums[0];
        for (int x : nums) { sum += x; mn = Math.min(mn, x); }
        return (int)(sum - (long)mn * nums.length);
    }
}
