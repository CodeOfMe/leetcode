// 1012. Numbers With Repeated Digits
class Solution {
    // 判断 n 十进制是否含重复数字
    private boolean hasRepeated(int n) {
        int[] cnt = new int[10];
        if (n == 0) return false;
        while (n > 0) {
            int d = n % 10;
            if (++cnt[d] > 1) return true;
            n /= 10;
        }
        return false;
    }

    // 排列数 P(n,k)
    private int permutation(int n, int k) {
        int prod = 1;
        for (int i = 0; i < k; i++) prod *= (n - i);
        return prod;
    }

    // 恰好 n 位无重复数字（不以 0 开头）的个数，n>=1
    private int nDigitNoRepeat(int n) {
        if (n == 1) return 9;
        return 9 * permutation(9, n - 1);
    }

    public int numDupDigitsAtMostN(int N) {
        String nStr = Integer.toString(N);
        int nDigit = nStr.length();
        int[] digits = new int[nDigit];
        for (int i = 0; i < nDigit; i++) digits[i] = nStr.charAt(i) - '0';
        int result = N - 1; // 初始：小于 N 的非重复数个数
        for (int i = 1; i < nDigit; i++) result -= nDigitNoRepeat(i);
        int prefix = 0;
        for (int i = 0; i < nDigit; i++) {
            int start = (i == 0 && digits[i] > 0) ? 1 : 0;
            for (int j = start; j < digits[i]; j++) {
                if (hasRepeated(prefix * 10 + j)) continue;
                result -= permutation(9 - i, nDigit - 1 - i);
            }
            prefix = prefix * 10 + digits[i];
        }
        return result + (hasRepeated(N) ? 1 : 0);
    }
}
