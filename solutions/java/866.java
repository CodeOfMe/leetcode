// 866. Prime Palindrome
import java.util.*;
class Solution {
    // 判断一个数是否为质数
    private boolean isPrime(int x) {
        if (x < 2 || x % 2 == 0) return x == 2;
        int r = (int) Math.sqrt(x);
        for (int i = 3; i <= r; i += 2)
            if (x % i == 0) return false;
        return true;
    }

    // 求 >=N 的最小回文质数：由前半段 x 生成回文 y
    public int primePalindrome(int N) {
        if (N >= 8 && N <= 11) return 11; // 特殊情况
        int len = String.valueOf(N).length();
        int start = (int) Math.pow(10, len / 2); // 10^(len//2)
        for (int x = start; x < 100000; x++) {
            String s = String.valueOf(x);
            String t = new StringBuilder(s.substring(0, s.length() - 1)).reverse().toString();
            int y = Integer.parseInt(s + t); // 拼成回文
            if (y >= N && isPrime(y)) return y;
        }
        return -1;
    }
}
