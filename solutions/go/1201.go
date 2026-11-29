// 1201. Ugly Number III
package sol

// 最大公约数
func gcd(a, b int64) int64 {
    for b != 0 {
        a, b = b, a%b
    }
    return a
}

// 二分查找第 n 个能被 a/b/c 任一整除的丑数
func nthUglyNumber(n int, a int, b int, c int) int {
    A, B, C := int64(a), int64(b), int64(c)
    ab := A * B / gcd(A, B)
    ac := A * C / gcd(A, C)
    bc := B * C / gcd(B, C)
    abc := ab * C / gcd(ab, C)

    var l, r int64 = 1, 2000000000
    for l < r {
        mid := (l + r) / 2
        cnt := mid/A + mid/B + mid/C - mid/ab - mid/ac - mid/bc + mid/abc
        if cnt < int64(n) {
            l = mid + 1
        } else {
            r = mid
        }
    }
    return int(l)
}
