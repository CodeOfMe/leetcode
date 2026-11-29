// 1012. Numbers With Repeated Digits
package sol

import "strconv"

// hasRepeated 判断 n 十进制是否含重复数字。
func hasRepeated(n int) bool {
    if n == 0 {
        return false
    }
    var cnt [10]int
    for n > 0 {
        d := n % 10
        cnt[d]++
        if cnt[d] > 1 {
            return true
        }
        n /= 10
    }
    return false
}

// permutation 排列数 P(n,k)。
func permutation(n, k int) int {
    prod := 1
    for i := 0; i < k; i++ {
        prod *= (n - i)
    }
    return prod
}

// nDigitNoRepeat 恰好 n 位无重复数字（不以 0 开头）的个数，n>=1。
func nDigitNoRepeat(n int) int {
    if n == 1 {
        return 9
    }
    return 9 * permutation(9, n-1)
}

// numDupDigitsAtMostN 返回 <=N 且不含重复数字的正整数个数（即 N 减去重复数字个数）。
func numDupDigitsAtMostN(N int) int {
    NStr := strconv.Itoa(N)
    nDigit := len(NStr)
    digits := make([]int, nDigit)
    for i := 0; i < nDigit; i++ {
        digits[i] = int(NStr[i] - '0')
    }
    result := N - 1 // 初始：小于 N 的非重复数个数
    for i := 1; i < nDigit; i++ {
        result -= nDigitNoRepeat(i)
    }
    prefix := 0
    for i := 0; i < nDigit; i++ {
        start := 0
        if i == 0 && digits[i] > 0 {
            start = 1
        }
        for j := start; j < digits[i]; j++ {
            if hasRepeated(prefix*10 + j) {
                continue
            }
            result -= permutation(9-i, nDigit-1-i)
        }
        prefix = prefix*10 + digits[i]
    }
    if hasRepeated(N) {
        return result + 1
    }
    return result
}
