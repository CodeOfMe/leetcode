// 581. Shortest Unsorted Continuous Subarray
import java.util.*;

class Solution {
    // 寻找数组中未排序的子数组长度：排序后比较首尾不匹配位置
    public int findUnsortedSubarray(int[] nums) {
        int[] arr = nums.clone();
        Arrays.sort(arr);

        int i = nums.length - 1;
        for (i = 0; i < arr.length; i++) {
            if (arr[i] != nums[i]) break;
        }
        int j = arr.length - 1;
        while (j >= 0) {
            if (arr[j] != nums[j]) break;
            j -= 1;
        }
        return i < j ? j - i + 1 : 0;
    }
}
