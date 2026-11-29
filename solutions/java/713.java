// 713. Subarray Product Less Than K
import java.util.*;
class Solution {
    public int numSubarrayProductLessThanK(int[] nums, int k) {
        int l = 0, res = 0;
        long cur = 1;   // 用 long 防溢出，对齐 Python 的任意精度
        for (int i = 0; i < nums.length; i++) {
            cur *= nums[i];   // 加入当前元素
            while (cur >= k && l < i) {   // 乘积过大则收缩左边界
                cur /= nums[l];
                l++;
            }
            if (cur < k) res += i - l + 1;
        }
        return res;
    }
}
