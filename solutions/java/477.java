// 477. Total Hamming Distance
import java.util.*;
class Solution {
    // 统计每个二进制位上 1 的个数 ones[i]，每个位贡献 ones[i]*(n-ones[i])
    public int totalHammingDistance(int[] nums) {
        int[] ones = new int[32];
        int n = nums.length;
        for (int num : nums) {
            long v = num & 0xffffffffL;
            for (int b = 0; v > 0; b++) {
                if ((v & 1L) == 1L) ones[b] += 1;
                v >>= 1;
            }
        }
        int res = 0;
        for (int one : ones) res += one * (n - one);
        return res;
    }
}
