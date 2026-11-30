// 907. Sum of Subarray Minimums
import java.util.*;
class Solution {
    // 单调栈：对每个元素 cur，找出它作为最小值的子数组个数。
    // 前后加哨兵（取 Integer.MIN_VALUE，等价于 Python 的 -inf，因 A[i] >= 1）。
    // 当当前值小于栈顶时弹出栈顶 cur，其贡献为 A[cur] * (i - cur) * (cur - 新栈顶)。
    // 累加用 long 防溢出，最后对 1e9+7 取模。
    public int sumSubarrayMins(int[] A) {
        final long MOD = 1000000007L;
        int m = A.length + 2;
        int[] ext = new int[m];
        ext[0] = Integer.MIN_VALUE;
        for (int i = 0; i < A.length; i++) ext[i + 1] = A[i];
        ext[m - 1] = Integer.MIN_VALUE;

        long res = 0;
        Deque<Integer> stack = new ArrayDeque<>();
        for (int i = 0; i < m; i++) {
            while (!stack.isEmpty() && ext[stack.peekLast()] > ext[i]) {
                int cur = stack.pollLast();
                res += (long) ext[cur] * (i - cur) * (cur - stack.peekLast());
            }
            stack.addLast(i);
        }
        return (int)(res % MOD);
    }
}
