// 462. Minimum Moves to Equal Array Elements II
import java.util.*;

class Solution {
    // 排序后取中位数 m = nums[(n-1)/2]，答案是所有元素到中位数的距离之和
    public int minMoves2(int[] nums) {
        Arrays.sort(nums);
        int m = nums[(nums.length - 1) / 2];
        long res = 0;
        for (int num : nums) res += Math.abs((long) num - m);
        return (int) res;
    }
}
