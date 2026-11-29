// 868. Binary Gap
import java.util.*;
class Solution {
    // 计算二进制表示中相邻两个 1 之间的最大距离（按 MSB 优先遍历）
    public int binaryGap(int N) {
        int bits = 0, t = N;
        while (t > 0) { bits++; t >>= 1; } // N 的二进制位数
        int pre = 0, dist = 0;
        for (int i = 0; i < bits; i++) {
            int bit = (N >> (bits - 1 - i)) & 1; // 最高位起第 i 位
            if (bit == 1) {
                dist = Math.max(dist, i - pre);
                pre = i;
            }
        }
        return dist;
    }
}
