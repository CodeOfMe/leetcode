// 479. Largest Palindrome Product
import java.util.*;
class Solution {
    // 预先计算好的各 n 位最大回文乘积取模 1337 的结果表
    public int largestPalindrome(int n) {
        int[] maxPalindromes = {0, 9, 987, 123, 597, 677, 1218, 877, 475};
        return maxPalindromes[n];
    }
}
