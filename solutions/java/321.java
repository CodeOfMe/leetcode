// 321. Create Maximum Number
import java.util.*;

class Solution {
    // 比较 a[i:] 与 b[j:] 的字典序，返回 >=0 表示 a[i:] >= b[j:]
    private int lexCmp(int[] a, int i, int[] b, int j) {
        while (i < a.length && j < b.length) {
            if (a[i] > b[j]) return 1;
            if (a[i] < b[j]) return -1;
            i++; j++;
        }
        if (i < a.length) return 1; // 前缀相同，更长者更大
        if (j < b.length) return -1;
        return 0;
    }

    // 从 arr 贪心选出长度为 l 的最大字典序子序列
    private int[] makeArr(int[] arr, int l) {
        int n = arr.length;
        int[] res = new int[l];
        int i = 0;
        for (int r = l - 1; r >= 0; r--) {
            int end = n - r; // 搜索窗口 [i, end)，保证后面还够选 r 个
            int best = i;
            for (int j = i + 1; j < end; j++) {
                if (arr[j] > arr[best]) best = j; // 严格 > 保证并列时取最左
            }
            res[l - 1 - r] = arr[best];
            i = best + 1;
        }
        return res;
    }

    // 合并两个数组，使结果字典序最大
    private int[] mergeArr(int[] a, int[] b) {
        int[] res = new int[a.length + b.length];
        int i = 0, j = 0, t = 0;
        while (i < a.length && j < b.length) {
            if (lexCmp(a, i, b, j) >= 0) res[t++] = a[i++];
            else res[t++] = b[j++];
        }
        while (i < a.length) res[t++] = a[i++];
        while (j < b.length) res[t++] = b[j++];
        return res;
    }

    // 枚举从 nums1 取 m 个、从 nums2 取 k-m 个的所有组合，取最大
    public int[] maxNumber(int[] nums1, int[] nums2, int k) {
        int[] best = null;
        for (int m = 0; m <= k; m++) {
            if (m > nums1.length || k - m > nums2.length) continue;
            int[] a1 = makeArr(nums1, m);
            int[] a2 = makeArr(nums2, k - m);
            int[] merged = mergeArr(a1, a2);
            if (best == null || lexCmp(merged, 0, best, 0) > 0) best = merged;
        }
        return best == null ? new int[0] : best;
    }
}
