// 667. Beautiful Arrangement II
import java.util.*;

class Solution {
    // 构造 1..n 的排列，使相邻元素之差恰好覆盖 k 个不同值
    public List<Integer> constructArray(int n, int k) {
        List<Integer> res = new ArrayList<>();
        for (int i = 0; i < n; i++) res.add(0);
        int left = 0, right = n + 1;
        for (int i = 0; i < n; i++) {
            // k 用完后按奇偶性填充剩余递增/递减序列
            if (k == 1) {
                if (i % 2 == 0) {
                    while (i < n) res.set(i++, --right);
                } else {
                    while (i < n) res.set(i++, ++left);
                }
                return res;
            }
            // 否则按奇偶交替取两端，同时减少 k
            if (i % 2 != 0) res.set(i, --right);
            else res.set(i, ++left);
            k--;
        }
        return res;
    }
}
