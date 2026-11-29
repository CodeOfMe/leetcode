// 693. Binary Number with Alternating Bits
import java.util.*;
class Solution {
    // n ^ (n>>1) 全为 1 时即为交替位
    public boolean hasAlternatingBits(int n) {
        long x = (long) n ^ ((long) n >> 1);
        return (x & (x + 1)) == 0;
    }
}
