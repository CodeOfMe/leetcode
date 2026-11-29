// 561. Array Partition I
import java.util.*;
class Solution {
    // 排序后每对取较小者求和：即取排序后偶数下标元素之和
    public int arrayPairSum(int[] nums) {
        Arrays.sort(nums);
        int sum = 0;
        for (int i = 0; i < nums.length; i += 2) sum += nums[i]; // 每对中的较小者
        return sum;
    }
}
