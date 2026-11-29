// 992. Subarrays with K Different Integers
import java.util.*;
class Solution {
    // 统计最多 K 种不同整数的子数组数
    int atMostK(int[] A, int K) {
        Map<Integer, Integer> count = new HashMap<>();
        int res = 0, i = 0;
        for (int j = 0; j < A.length; j++) {
            if (count.getOrDefault(A[j], 0) == 0) K--;
            count.merge(A[j], 1, Integer::sum);
            while (K < 0) {
                count.merge(A[i], -1, Integer::sum);
                if (count.get(A[i]) == 0) K++;
                i++;
            }
            res += j - i + 1;
        }
        return res;
    }
    public int subarraysWithKDistinct(int[] A, int K) {
        // 恰好 K 种 = 最多 K 种 - 最多 K-1 种
        return atMostK(A, K) - atMostK(A, K - 1);
    }
}
