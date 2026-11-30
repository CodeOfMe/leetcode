// 268. Missing Number
import java.util.*;
class Solution {
    // 解题思路：等差数列求和公式算出 0..n 总和，减去数组实际之和即为缺失的数字
    public int missingNumber(int[] nums) {
        int n = nums.length;
        int totalSum = n * (n + 1) / 2;
        int actualSum = 0;
        for (int v : nums) actualSum += v;
        return totalSum - actualSum;
    }
}
