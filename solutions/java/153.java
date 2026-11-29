// 153. Find Minimum in Rotated Sorted Array
import java.util.*;

class Solution {
    // 返回最小值：遍历取最小
    public int findMin(int[] nums) {
        int res = nums[0];
        for (int x : nums) {
            if (x < res) res = x;
        }
        return res;
    }
}
