// 719. Find K-th Smallest Pair Distance
import java.util.*;
class Solution {
    // 计算差值不超过 value 的对数：对每个 i，用二分找第一个 > array[i]+value 的位置（从 i 起），
    // 减去 i+1 得到满足条件的对数。忠实还原 Python 的 bisect_right 思路。
    int countPairsLTE(int[] a, int value) {
        int n = a.length, total = 0;
        for (int i = 0; i < n; i++) {
            int target = a[i] + value;
            int lo = i, hi = n;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (a[mid] <= target) lo = mid + 1;
                else hi = mid;
            }
            total += lo - i - 1;
        }
        return total;
    }

    public int smallestDistancePair(int[] nums, int k) {
        Arrays.sort(nums);
        int n = nums.length;
        // low 取相邻元素最小差值，high 取整个数组最大差值
        int low = Integer.MAX_VALUE;
        for (int i = 0; i + 1 < n; i++) low = Math.min(low, nums[i + 1] - nums[i]);
        int high = nums[n - 1] - nums[0];
        // 二分查找：找最小的 mid 使差值不超过 mid 的对数 >= k
        while (low < high) {
            int mid = low + (high - low) / 2;
            if (countPairsLTE(nums, mid) < k) low = mid + 1;
            else high = mid;
        }
        return low;
    }
}
