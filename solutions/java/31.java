// 31. Next Permutation
import java.util.*;
class Solution {
    // 从后向前找第一个可比位置 l，再找比它大的最右元素 r 交换，剩余部分排序
    public void nextPermutation(int[] nums) {
        boolean perm = false;
        int l = nums.length - 2;

        while (l >= 0) {
            int r = nums.length - 1;
            // 找比 nums[l] 大的最右元素
            while (l < r && nums[r] <= nums[l]) r--;

            if (r <= l) {
                l--;
            } else {
                // 交换 l 与 r，并把 l+1 之后的部分排序得到下一个排列
                int tmp = nums[l]; nums[l] = nums[r]; nums[r] = tmp;
                Arrays.sort(nums, l + 1, nums.length);
                perm = true;
                break;
            }
        }

        if (!perm) Arrays.sort(nums);
    }
}
