// 1191. K-Concatenation Maximum Sum
import java.util.*;
class Solution {
    // Kadane 算法：最大子数组和（允许空子数组，故下界为 0）
    private long kadane(int[] arr) {
        long res = 0, cur = 0;
        for (int num : arr) {
            cur = Math.max(num, num + cur);
            res = Math.max(res, cur);
        }
        return res;
    }

    public int kConcatenationMaxSum(int[] arr, int k) {
        final long mod = 1000000007L;
        if (k <= 1) return (int)(kadane(arr) % mod);
        // 数组元素总和，取 max(sum, 0)
        long sum = 0;
        for (int x : arr) sum += x;
        sum = Math.max(sum, 0);
        // 拼接两次的数组
        int[] doubled = new int[arr.length * 2];
        for (int i = 0; i < arr.length; i++) {
            doubled[i] = arr[i];
            doubled[i + arr.length] = arr[i];
        }
        long res = (((k - 2) % mod) * (sum % mod) + kadane(doubled)) % mod;
        return (int)res;
    }
}
