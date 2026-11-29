// 189. Rotate Array
import java.util.*;
class Solution {
    // 原地右旋 k 位（等价于 Python 的 nums[-n:]+nums[:-n]），用三次反转实现
    public void rotate(int[] nums, int k) {
        int n = k % nums.length;
        reverse(nums, 0, nums.length - 1);
        reverse(nums, 0, n - 1);
        reverse(nums, n, nums.length - 1);
    }
    private void reverse(int[] a, int l, int r) {
        while (l < r) { int t = a[l]; a[l] = a[r]; a[r] = t; l++; r--; }
    }
}
