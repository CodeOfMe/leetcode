// 204. Count Primes
import java.util.*;

class Solution {
    // 计算小于 n 的质数个数（埃拉托斯特尼筛法）
    public int countPrimes(int n) {
        // 如果 n 小于 2，直接返回 0
        if (n < 2) return 0;

        // 初始化布尔数组，标记每个索引是否为质数
        boolean[] isPrime = new boolean[n];
        Arrays.fill(isPrime, true);
        isPrime[0] = isPrime[1] = false; // 0 和 1 不是质数，必须显式排除

        for (int p = 2; (long) p * p < n; p++) {
            // 如果 isPrime[p] 没有被标记为 false，则 p 是质数
            if (isPrime[p]) {
                // 标记 p 的倍数为合数
                for (int i = p * p; i < n; i += p)
                    isPrime[i] = false;
            }
        }

        // 统计数组中 true 的数量，即质数个数
        int count = 0;
        for (boolean v : isPrime) if (v) count++;
        return count;
    }
}
