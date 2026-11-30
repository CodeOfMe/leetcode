// 454. 4Sum II
import java.util.*;
class Solution {
    // 统计 A+B 所有两数之和的频次，再累加 -(C+D) 在其中的出现次数
    public int fourSumCount(int[] nums1, int[] nums2, int[] nums3, int[] nums4) {
        Map<Integer, Integer> ab = new HashMap<>();
        for (int a : nums1) for (int b : nums2) ab.merge(a + b, 1, Integer::sum);
        int res = 0;
        for (int c : nums3) for (int d : nums4) res += ab.getOrDefault(-c - d, 0);
        return res;
    }
}
