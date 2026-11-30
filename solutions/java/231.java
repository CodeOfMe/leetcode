// 231. Power of Two
class Solution {
    // 逐个枚举 2 的幂，直到超过 n 为止
    public boolean isPowerOfTwo(int n) {
        long p = 1;
        while (p <= n) {
            if (p == n) return true;
            p *= 2;
        }
        return false;
    }
}
