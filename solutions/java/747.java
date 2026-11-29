// 747. Largest Number At Least Twice of Others
import java.util.*;
class Solution {
    public int dominantIndex(int[] nums) {
        // 找最大值 mx 及其索引
        int mx = nums[0], idx = 0;
        for (int i = 1; i < nums.length; i++)
            if (nums[i] > mx) { mx = nums[i]; idx = i; }
        // 检查其余元素是否都 <= mx/2（用 num*2 <= mx 避免整除）
        for (int x : nums)
            if (x < mx && (long) x * 2 > mx) return -1;
        return idx;
    }
}
