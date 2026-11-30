// 367. Valid Perfect Square
import java.util.*;
class Solution {
    // 从 1 开始逐步增大 i，直到 i*i 超过 num。
    // 用 long 计算 i*i 避免 int 溢出。
    public boolean isPerfectSquare(int num) {
        long i = 1;
        while (i * i <= num) {
            if (i * i < num) {
                i += 1;
            } else if (i * i == num) {
                return true; // 找到完全平方数
            }
        }
        return false; // 循环结束仍未找到
    }
}
