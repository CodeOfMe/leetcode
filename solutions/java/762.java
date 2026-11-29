// 762. Prime Number of Set Bits in Binary Representation
import java.util.*;
class Solution {
    public int countPrimeSetBits(int left, int right) {
        // 统计 [L,R] 内二进制 1 的个数为素数的整数个数。
        // 忠实还原 Python：每轮同时检查 L 与 R，再 L++、R--（当 L==R 时会重复计数）。
        Set<Integer> prime = new HashSet<>(Arrays.asList(2,3,5,7,11,13,17,19));
        int count = 0;
        for (int L = left, R = right; L <= R; L++, R--) {
            if (prime.contains(Integer.bitCount(L))) count++;
            if (prime.contains(Integer.bitCount(R))) count++;
        }
        return count;
    }
}
