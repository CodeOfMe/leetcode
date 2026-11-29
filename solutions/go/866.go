// 866. Prime Palindrome
package sol

import "strconv"

// 判断一个数是否为质数
func isPrime866(x int) bool {
    if x < 2 || x%2 == 0 {
        return x == 2
    }
    r := int(sqrt866(float64(x)))
    for i := 3; i <= r; i += 2 {
        if x%i == 0 {
            return false
        }
    }
    return true
}

func sqrt866(v float64) float64 {
    // 用牛顿法求平方根，避免额外导入 math
    if v <= 0 {
        return 0
    }
    z := v
    for i := 0; i < 40; i++ {
        z = (z + v/z) / 2
    }
    return z
}

// 求 >=N 的最小回文质数：由前半段 x 生成回文 y
func primePalindrome(N int) int {
    if N >= 8 && N <= 11 {
        return 11 // 特殊情况
    }
    ln := len(strconv.Itoa(N))
    start := 1
    for i := 0; i < ln/2; i++ {
        start *= 10 // 10^(len//2)
    }
    for x := start; x < 100000; x++ {
        s := strconv.Itoa(x)
        t := s[:len(s)-1] // 去掉末位
        // 反转 t
        rev := []byte{}
        for i := len(t) - 1; i >= 0; i-- {
            rev = append(rev, t[i])
        }
        y, _ := strconv.Atoi(s + string(rev)) // 拼成回文
        if y >= N && isPrime866(y) {
            return y
        }
    }
    return -1
}
