// 1191. K-Concatenation Maximum Sum
package sol

// Kadane 算法：最大子数组和（允许空子数组，故下界为 0）
func kadane(arr []int) int64 {
    var res, cur int64 = 0, 0
    for _, num := range arr {
        n := int64(num)
        if n > n+cur {
            cur = n
        } else {
            cur = n + cur
        }
        if cur > res {
            res = cur
        }
    }
    return res
}

func kConcatenationMaxSum(arr []int, k int) int {
    const mod int64 = 1000000007
    if k <= 1 {
        return int(kadane(arr) % mod)
    }
    // 数组元素总和，取 max(sum, 0)
    var sum int64 = 0
    for _, x := range arr {
        sum += int64(x)
    }
    if sum < 0 {
        sum = 0
    }
    // 拼接两次的数组
    doubled := append(append([]int{}, arr...), arr...)
    res := ((int64(k)-2)%mod*(sum%mod) + kadane(doubled)) % mod
    return int(res)
}
