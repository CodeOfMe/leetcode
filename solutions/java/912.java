// 912. Sort an Array
import java.util.*;
class Solution {
    // 随机选枢轴做三路快排，对应 Python 里 random.choice + lt/eq/gt 分治
    public int[] sortArray(int[] nums) {
        qs(nums, 0, nums.length - 1);
        return nums;
    }

    private void qs(int[] a, int lo, int hi) {
        if (lo >= hi) return;
        int pivot = a[lo + (int)(Math.random() * (hi - lo + 1))];
        int l = lo, i = lo, g = hi;
        while (i <= g) {
            if (a[i] < pivot) { int t = a[l]; a[l] = a[i]; a[i] = t; l++; i++; }
            else if (a[i] > pivot) { int t = a[g]; a[g] = a[i]; a[i] = t; g--; }
            else i++;
        }
        qs(a, lo, l - 1);
        qs(a, g + 1, hi);
    }
}
