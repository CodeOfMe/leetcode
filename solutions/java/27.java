// 27. Remove Element
import java.util.*;
class Solution {
    // 双指针：把不等于 val 的元素依次前移，返回新长度
    public int removeElement(int[] nums, int val) {
        int i = 0;
        for (int num : nums) {
            if (num != val) {
                nums[i] = num;
                i++;
            }
        }
        return i;
    }
}
