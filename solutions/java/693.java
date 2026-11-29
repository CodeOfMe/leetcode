// 693. Binary Number with Alternating Bits
import java.util.*;
class Solution {
    // n ^ (n>>1) 应该全为 1；全 1 时加 1 进位后为 0
    public boolean hasAlternatingBits(int n) {
        long x = (long) n ^ ((long) n >> 1);
        return (x & (x + 1)) == 0;
    }
}
