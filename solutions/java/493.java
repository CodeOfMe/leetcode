// 493. Reverse Pairs
import java.util.*;
class Solution {
    int res = 0;

    // 分治合并并统计逆序对：对每个 r in right，
    // add = len(left) - lowerBound(left, 2*r)，add 为 0 即停止。
    private int lowerBound(int[] a, int target) {
        int lo = 0, hi = a.length;
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (a[mid] < target) lo = mid + 1;
            else hi = mid;
        }
        return lo;
    }

    private int[] mergeSort(int[] nums, int lo, int hi) {
        int n = hi - lo;
        if (n <= 1) {
            int[] out = new int[n];
            for (int i = 0; i < n; i++) out[i] = nums[lo + i];
            return out;
        }
        int mid = lo + n / 2;
        int[] left = mergeSort(nums, lo, mid);
        int[] right = mergeSort(nums, mid, hi);

        for (int r : right) {
            int add = left.length - lowerBound(left, 2 * r);
            if (add == 0) break;
            res += add;
        }

        int[] out = new int[n];
        int i = 0, j = 0, k = 0;
        while (i < left.length && j < right.length) out[k++] = left[i] <= right[j] ? left[i++] : right[j++];
        while (i < left.length) out[k++] = left[i++];
        while (j < right.length) out[k++] = right[j++];
        return out;
    }

    public int reversePairs(int[] nums) {
        res = 0;
        mergeSort(nums, 0, nums.length);
        return res;
    }
}
