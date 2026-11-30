// 1004. Max Consecutive Ones III
import java.util.*;

class Solution {
    public int longestOnes(int[] A, int K) {
        // 初始化零的位置列表，包括边界值 -1 和 len(A)
        List<Integer> zeros = new ArrayList<>();
        zeros.add(-1);
        for (int i = 0; i < A.length; i++)
            if (A[i] == 0) zeros.add(i);
        zeros.add(A.length);

        int res = 0;
        // 遍历零的位置列表，找到最大连续 1 的长度
        for (int j = K + 1; j < zeros.size(); j++)
            res = Math.max(res, zeros.get(j) - zeros.get(j - K - 1) - 1);

        // 对应 Python 的 `res or K and len(A)`
        if (res == 0 && K != 0) res = A.length;
        return res;
    }
}
