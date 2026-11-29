// 300. Longest Increasing Subsequence
import java.util.*;
class Solution {
    public int lengthOfLIS(int[] nums) {
        // 贪心 + 二分：tails 存各长度递增子序列的最小结尾，size 为当前最长长度
        int[] tails = new int[nums.length];
        int size = 0;
        for (int x : nums) {
            // 在 tails[0..size) 中二分找第一个 >= x 的位置 i
            int i = 0, j = size;
            while (i != j) {
                int m = (i + j) / 2;
                if (tails[m] < x) i = m + 1;
                else j = m;
            }
            tails[i] = x;
            size = Math.max(i + 1, size);
        }
        return size;
    }
}
