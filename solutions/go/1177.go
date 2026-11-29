// 1177. Can Make Palindrome from Substring
package sol

import "math/bits"

// 前缀异或掩码，奇数个数 - 2*k <= 1 时可变成回文，与 Python 版一致
func canMakePaliQueries(s string, queries [][]int) []bool {
    n := len(s)
    pref := make([]uint32, n+1)
    for i := 0; i < n; i++ {
        pref[i+1] = pref[i] ^ (1 << (s[i] - 'a'))
    }
    res := make([]bool, len(queries))
    for t, q := range queries {
        i, j, k := q[0], q[1], q[2]
        odd := bits.OnesCount32(pref[i] ^ pref[j+1])
        res[t] = odd-k*2 <= 1
    }
    return res
}
