// 961. N-Repeated Element in Size 2N Array
import java.util.*;
class Solution {
    public int repeatedNTimes(int[] A) {
        // 题目保证仅一个元素重复，返回第一个重复出现的即可
        for (int i = 0; i < A.length; i++)
            for (int j = i + 1; j < A.length; j++)
                if (A[i] == A[j]) return A[i];
        return A[0];
    }
}
