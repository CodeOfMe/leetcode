// 283. Move Zeroes
import java.util.*;
class Solution {
    public void moveZeroes(int[] nums) {
        // 把所有 0 移到末尾，非零元素保持原有相对顺序（与原 Python 结果等价）
        int write = 0;
        for (int i = 0; i < nums.length; i++)
            if (nums[i] != 0) nums[write++] = nums[i];
        while (write < nums.length) nums[write++] = 0;
    }
}
