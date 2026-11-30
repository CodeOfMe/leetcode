// 343. Integer Break
import java.util.*;

class Solution {
    // 整数分割：把 n 拆成至少两个正整数之和，求最大乘积
    public int integerBreak(int n) {
        // pre 存储 n 小于 7 时的预计算结果
        List<Integer> pre = new ArrayList<>(Arrays.asList(0, 1, 1, 2, 4, 6, 9));
        if (n < 7) return pre.get(n);  // n < 7 直接返回预计算结果

        // n >= 7 时动态规划递推
        for (int i = 7; i <= n; i++) {
            pre.add(Math.max(pre.get(i - 2) * 2, pre.get(i - 3) * 3));
        }
        return pre.get(pre.size() - 1);
    }
}
