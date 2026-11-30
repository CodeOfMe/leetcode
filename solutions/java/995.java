// 995. Minimum Number of K Consecutive Bit Flips
import java.util.*;
class Solution {
    public int minKBitFlips(int[] a, int k) {
        // 用队列 q 记录每个翻转区间的结束位置；队列长度奇偶决定当前位置是否被翻转。
        Deque<Integer> q = new ArrayDeque<>();
        int res = 0;
        for (int i = 0; i < a.length; i++) {
            if (q.size() % 2 != 0 && a[i] == 1 || q.size() % 2 == a[i] && a[i] == 0) {
                res++;
                q.add(i + k - 1);
            }
            if (!q.isEmpty() && q.peekFirst() == i) q.pollFirst();
            if (!q.isEmpty() && q.peekLast() >= a.length) return -1;
        }
        return res;
    }
}
