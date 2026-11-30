// 327. 区间和的个数
import java.util.*;

class Solution {
    public int countRangeSum(int[] nums, int lower, int upper) {
        // 维护一个有序的前缀和数组 sums，初始含 0
        List<Long> sums = new ArrayList<>();
        sums.add(0L);
        long sm = 0, res = 0;

        for (int num : nums) {
            sm += num;
            // 统计区间和落在 [lower, upper] 内的子数组个数，用二分查找加速
            int r = upperBound(sums, sm - (long) lower);
            int l = lowerBound(sums, sm - (long) upper);
            res += r - l;

            // 把新的前缀和插入有序数组，保持有序（bisect.insort）
            sums.add(lowerBound(sums, sm), sm);
        }
        return (int) res;
    }

    // 返回第一个 > key 的下标（bisect_right）
    private int upperBound(List<Long> a, long key) {
        int lo = 0, hi = a.size();
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (a.get(mid) <= key) lo = mid + 1; else hi = mid;
        }
        return lo;
    }

    // 返回第一个 >= key 的下标（bisect_left）
    private int lowerBound(List<Long> a, long key) {
        int lo = 0, hi = a.size();
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (a.get(mid) < key) lo = mid + 1; else hi = mid;
        }
        return lo;
    }
}
