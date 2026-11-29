// 1186. Maximum Subarray Sum with One Deletion
import java.util.*;
class Solution {
    // 用前缀/后缀最大子数组和（Kadane 变体），枚举被删除的位置
    public int maximumSum(int[] arr) {
        int n = arr.length;
        int[] lSum = new int[n]; // 以 i 结尾的最大子数组和
        int[] rSum = new int[n]; // 以 i 开头的最大子数组和

        // 正向累积：sm - mn 即以 i 结尾的最大子数组和
        int sm = 0, mn = 0;
        for (int i = 0; i < n; i++) {
            sm += arr[i];
            lSum[i] = sm - mn;
            mn = Math.min(mn, sm);
        }
        // 逆向累积：以 i 开头的最大子数组和
        sm = 0; mn = 0;
        for (int i = n - 1; i >= 0; i--) {
            sm += arr[i];
            rSum[i] = sm - mn;
            mn = Math.min(mn, sm);
        }

        int res = Integer.MIN_VALUE, mx = Integer.MIN_VALUE;
        boolean hasNonNeg = false;
        for (int i = 0; i < n; i++) {
            int cur = (arr[i] >= 0) ? lSum[i] + rSum[i] - arr[i]
                                    : lSum[i] + rSum[i] - 2 * arr[i];
            res = Math.max(res, cur);
            if (arr[i] >= 0) hasNonNeg = true;
            mx = Math.max(mx, arr[i]);
        }
        // 有非负数则返回带删除的最大和，否则只能保留单个最大值
        return hasNonNeg ? res : mx;
    }
}
