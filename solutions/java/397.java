// 397. Integer Replacement
class Solution {
    // 输入整数 n，返回把它变成 1 所需的最少操作次数。
    // 偶数除以 2；奇数分别尝试 n+1 与 n-1，取较小的操作次数再加 1。
    // n = 2^31 - 1 时 n+1 会溢出 int（Python 是任意精度整数），内部用 long。
    private int helper(long n) {
        if (n == 1) return 0;
        if (n % 2 == 0) return helper(n / 2) + 1;
        return Math.min(helper(n + 1), helper(n - 1)) + 1;
    }

    public int integerReplacement(int n) {
        return helper((long) n);
    }
}
