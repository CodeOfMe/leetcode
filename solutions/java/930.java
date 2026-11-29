// 930. Binary Subarrays With Sum
import java.util.*;
class Solution {
    // 用哈希表记录前缀和出现次数，累加和为 goal 的连续子数组数量
    public int numSubarraysWithSum(int[] A, int goal) {
        Map<Integer, Integer> sums = new HashMap<>();   // 前缀和出现次数
        int res = 0, sm = 0;
        for (int a : A) {
            sm += a;
            res += sums.getOrDefault(sm - goal, 0) + (sm == goal ? 1 : 0);
            sums.put(sm, sums.getOrDefault(sm, 0) + 1);
        }
        return res;
    }
}
