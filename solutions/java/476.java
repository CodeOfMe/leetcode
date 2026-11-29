// 476. Number Complement
import java.util.*;
class Solution {
    // 计算 num 二进制表示（去掉前导 0）中每一位取反后的值，等价于与全 1 掩码异或
    public int findComplement(int num) {
        long mask = 0, v = num & 0xffffffffL;
        while (v > 0) { mask = (mask << 1) | 1L; v >>= 1; }
        return (int)((num & 0xffffffffL) ^ mask);
    }
}
