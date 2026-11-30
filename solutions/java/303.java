// 303. Range Sum Query - Immutable
import java.util.*;

class NumArray {
    // 前缀和：构造时原地累加，sumRange 做差 O(1)。
    private int[] nums;

    public NumArray(int[] nums) {
        this.nums = nums;
        for (int i = 1; i < nums.length; i++) {
            this.nums[i] += this.nums[i - 1];
        }
    }

    public int sumRange(int i, int j) {
        return i > 0 ? nums[j] - nums[i - 1] : nums[j];
    }
}
