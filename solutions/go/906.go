// 906. Super Palindromes
package sol

import (
    "fmt"
    "math"
    "strconv"
)

// 判断 v 的十进制表示是否为回文
func isPal(v int64) bool {
    s := strconv.FormatInt(v, 10)
    for i, j := 0, len(s)-1; i < j; i, j = i+1, j-1 {
        if s[i] != s[j] {
            return false
        }
    }
    return true
}

// 由根 i 构造回文：odd=false 得 x + reverse(x)；odd=true 得 x + reverse(x 去掉末位)
func buildPal(i int64, odd bool) int64 {
    x := strconv.FormatInt(i, 10)
    out := x
    start := len(x) - 1
    if odd {
        start = len(x) - 2
    }
    for t := start; t >= 0; t-- {
        out += string(x[t])
    }
    v, _ := strconv.ParseInt(out, 10, 64)
    return v
}

func superpalindromesInRange(left string, right string) int {
    L, _ := strconv.ParseInt(left, 10, 64)
    R, _ := strconv.ParseInt(right, 10, 64)

    // 计算左右边界的平方根并取整
    leftSqrt := int64(math.Floor(math.Sqrt(float64(L))))
    rightSqrt := int64(math.Ceil(math.Sqrt(float64(R))))

    // 根据平方根的位数与奇偶性，确定回文根的位数范围
    n1 := len(strconv.FormatInt(leftSqrt, 10))
    n2 := len(strconv.FormatInt(rightSqrt, 10))
    if n1%2 != 0 {
        n1 = n1/2 + 1
    } else {
        n1 = n1 / 2
    }
    if n2%2 != 0 {
        n2 = n2/2 + 1
    } else {
        n2 = n2 / 2
    }

    // 回文根的起始与结束值：start = 10^(n1-1)，end = 10^n2
    var start int64 = 1
    for t := 0; t < n1-1; t++ {
        start *= 10
    }
    var end int64 = 1
    for t := 0; t < n2; t++ {
        end *= 10
    }

    ans := 0
    for i := start; i < end; i++ {
        x := strconv.FormatInt(i, 10)
        num1 := buildPal(i, false)
        var num2 int64 = 0
        if len(x)%2 == 1 {
            num2 = buildPal(i, true)
        }
        for _, num := range []int64{num1, num2} {
            if num == 0 {
                continue
            }
            // num > 1e9 时 num*num > 1e18 >= R，必不落在 [L,R]，跳过避免溢出
            if num > 1000000000 {
                continue
            }
            cand := num * num
            if L <= cand && cand <= R && isPal(cand) {
                ans++
            }
        }
    }
    _ = fmt.Sprint()
    return ans
}
