// 665. Non-decreasing Array
import java.util.*;
class Solution {
    // 找到首个 nums[i] > nums[i+1]，尝试两种修正，都失败则返回 false
    private boolean isSorted(int[] a) {
        for (int i = 0; i + 1 < a.length; i++) if (a[i] > a[i + 1]) return false;
        return true;
    }
    public boolean checkPossibility(int[] nums) {
        for (int i = 0; i + 1 < nums.length; i++) {
            if (nums[i] > nums[i + 1]) {
                int[] mod1 = nums.clone();
                int[] mod2 = nums.clone();
                mod1[i] = nums[i + 1];
                mod2[i + 1] = nums[i];
                if (!isSorted(mod1) && !isSorted(mod2)) return false;
            }
        }
        return true;
    }
}
