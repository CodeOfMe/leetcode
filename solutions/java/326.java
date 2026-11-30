// 326. 3 的幂
import java.util.*;

class Solution {
    // 判断一个数是否是 3 的幂次方
    public boolean isPowerOfThree(int n) {
        long i = 1;
        // 循环计算 3 的幂次，直到 i >= n（用 long 防止溢出）
        while (i < n) {
            i *= 3;
        }
        // 检查最终结果是否等于 n
        return i == n;
    }
}
