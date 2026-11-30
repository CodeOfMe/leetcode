// 633. Sum of Square Numbers
import java.util.*;
class Solution {
    // 遍历 0..sqrt(c)，检查 c - i*i 是否为完全平方数
    public boolean judgeSquareSum(int c) {
        long cc = c;
        for (long i = 0; i * i <= cc; i++) {
            long rem = cc - i * i;
            long s = (long) Math.sqrt(rem);
            while ((s + 1) * (s + 1) <= rem) s++;
            while (s * s > rem) s--;
            if (s * s == rem) return true;
        }
        return false;
    }
}
