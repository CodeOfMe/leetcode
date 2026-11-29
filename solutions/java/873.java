// 873. Length of Longest Fibonacci Subsequence
import java.util.*;
class Solution {
    public int lenLongestFibSubseq(int[] A) {
        int n = A.length;
        Map<Long, Integer> pair = new HashMap<>(); // (a,b) 打包成 64 位键 -> 长度
        Set<Integer> back = new HashSet<>();       // 已遍历过的元素
        int res = 0;
        for (int i = 0; i < n; i++) {
            back.add(A[i]);
            int j = i + 1;
            long mx = 2L * A[i];
            while (j < n && A[j] < mx) {
                long k = ((long)(A[j] - A[i]) << 32) | (A[i] & 0xffffffffL);
                int v;
                Integer prev = pair.get(k);
                if (prev != null) {
                    v = prev + 1; // 前一对存在，长度加 1
                } else {
                    v = back.contains(A[j] - A[i]) ? 3 : 2;
                }
                pair.put(((long)A[i] << 32) | (A[j] & 0xffffffffL), v);
                res = Math.max(res, v);
                j++;
            }
        }
        return res > 2 ? res : 0;
    }
}
