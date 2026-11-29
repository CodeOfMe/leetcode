// 7. Reverse Integer
import java.util.*;
class Solution {
    public int reverse(int x) {
        // 用 long 保存反转结果，避免反转过程中溢出 32 位
        long sign = x < 0 ? -1 : 1;
        long ax = sign * (long) x;  // 先取绝对值，负号最后再乘回去

        long rev = 0;
        while (ax > 0) {
            rev = rev * 10 + ax % 10;  // 逐位反转
            ax /= 10;
        }
        long reversedX = sign * rev;

        // 检查反转后的整数值是否在 32 位有符号整数范围内
        return (-2147483648L <= reversedX && reversedX <= 2147483647L) ? (int) reversedX : 0;
    }
}
