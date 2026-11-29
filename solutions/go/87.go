// 87. Scramble String
package sol

import "sort"

// 判断 s1、s2 是否为扰动（搅乱）字符串
func isScramble(s1 string, s2 string) bool {
    n, m := len(s1), len(s2)
    if n != m {
        return false
    }
    return scramble(s1, s2)
}

func scramble(s1, s2 string) bool {
    n := len(s1)
    if n == 0 {
        return true
    }
    if n == 1 {
        return s1[0] == s2[0]
    }
    if s1 == s2 {
        return true
    }

    // 字符频次相同（等价于排序后相等），否则不可能是扰动串
    b1 := []byte(s1)
    b2 := []byte(s2)
    sort.Slice(b1, func(i, j int) bool { return b1[i] < b1[j] })
    sort.Slice(b2, func(i, j int) bool { return b2[i] < b2[j] })
    if string(b1) != string(b2) {
        return false
    }

    for i := 1; i < n; i++ {
        // 不交换：s1 前 i 对 s2 前 i，后段对后段
        if scramble(s1[:i], s2[:i]) && scramble(s1[i:], s2[i:]) {
            return true
        }
        // 交换：s1 前 i 对 s2 后 i，s1 后段对 s2 前段
        if scramble(s1[:i], s2[n-i:]) && scramble(s1[i:], s2[:n-i]) {
            return true
        }
    }
    return false
}
