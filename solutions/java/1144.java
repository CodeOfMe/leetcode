// 1144. Make Array Zigzag By Movement
import java.util.*;
class Solution {
    public int movesToMakeZigzag(int[] N) {
        int n = N.length;
        int[] moves = new int[n]; // 每个元素变成 zigzag 所需移动次数
        for (int i = 0; i < n; i++) {
            int mn = Integer.MAX_VALUE; // 左右邻居的最小值
            if (i - 1 >= 0) mn = Math.min(mn, N[i - 1]);
            if (i + 1 < n) mn = Math.min(mn, N[i + 1]);
            moves[i] = Math.max(0, N[i] - mn + 1);
        }
        int even = 0, odd = 0; // 偶数位之和 / 奇数位之和
        for (int i = 0; i < n; i++) {
            if (i % 2 == 0) even += moves[i];
            else odd += moves[i];
        }
        return Math.min(even, odd);
    }
}
