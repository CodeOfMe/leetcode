// 4. Median of Two Sorted Arrays
import java.util.*;
class Solution {
    public double findMedianSortedArrays(int[] nums1, int[] nums2) {
        // 合并两个有序数组，并排序
        int[] arr = new int[nums1.length + nums2.length];
        System.arraycopy(nums1, 0, arr, 0, nums1.length);
        System.arraycopy(nums2, 0, arr, nums1.length, nums2.length);
        Arrays.sort(arr);

        int n = arr.length;
        if (n % 2 == 0)
            // 长度为偶数，中位数是中间两个数的平均值
            return (arr[n / 2] + arr[n / 2 - 1]) / 2.0;
        // 长度为奇数，中位数是中间的那个数
        return arr[n / 2];
    }
}
