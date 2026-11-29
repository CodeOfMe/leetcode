// 869. Reordered Power of 2
package sol

// 统计一个非负整数的各位数字计数
func digitCount869(x int) [10]int {
    var cnt [10]int
    if x == 0 {
        cnt[0] = 1
        return cnt
    }
    for x > 0 {
        cnt[x%10]++
        x /= 10
    }
    return cnt
}

// 判断 N 重排数字后能否成为 2 的幂：与某个 2^c (c<32) 的数字计数相同即可
func reorderedPowerOf2(N int) bool {
    target := digitCount869(N)
    for c := 0; c < 32; c++ {
        if digitCount869(1 << c) == target {
            return true
        }
    }
    return false
}
