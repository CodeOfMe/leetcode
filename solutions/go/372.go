// 372. Super Pow
package sol

// 计算 a 的 b 次方对 1337 取模，b 是以数字数组给出的大指数。
// 逐位处理：result = result^10 * a^digit (mod 1337)，避免直接构造超大指数。
func modPow(base, exp, mod int) int {
    res := 1
    base %= mod
    for exp > 0 {
        if exp&1 == 1 {
            res = res * base % mod
        }
        base = base * base % mod
        exp >>= 1
    }
    return res
}

func superPow(a int, b []int) int {
    result := 1
    for _, d := range b {
        // 每读入一位数字 d：result = result^10 * a^d (mod 1337)
        result = modPow(result, 10, 1337) * modPow(a, d, 1337) % 1337
    }
    return result
}
