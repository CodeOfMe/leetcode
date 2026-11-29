// 410. Split Largest Sum of an Array
import java.util.*;

class Solution {
    // 验证在最大子数组和不超过 mid 的前提下，分割数是否小于 m
    boolean valid(long mid, int[] nums, int m) {
        long cnt = 0, sm = 0;
        for (int num : nums) {
            sm += num;
            if (sm > mid) {
                cnt += 1;
                if (cnt >= m) return false;
                sm = num;
            }
        }
        return true;
    }

    // 二分查找最小的最大子数组和
    public int splitArray(int[] nums, int m) {
        long mx = 0, sum = 0;
        for (int x : nums) { mx = Math.max(mx, x); sum += x; }
        long l = mx, h = sum;
        while (l < h) {
            long mid = (l + h) / 2;
            if (valid(mid, nums, m)) h = mid;
            else l = mid + 1;
        }
        return (int) l;
    }
}
