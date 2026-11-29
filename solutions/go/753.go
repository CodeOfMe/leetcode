// 753. Cracking the Safe
package sol

import "strings"

// 贪心构造 de Bruijn 序列：s 初始为 n-1 个 '0'，D 为 '9876543210' 的最后 k 个字符。
// 迭代 k^n 次，每次选 D 中第一个使新后缀 (s+d)[-n:] 尚未出现在 s 中的数字 d 追加。
func crackSafe(n int, k int) string {
    total := 1
    for i := 0; i < n; i++ {
        total *= k // k^n
    }
    s := strings.Repeat("0", n-1)
    D := "9876543210"[10-k:] // 最后 k 个字符

    for iter := 0; iter < total; iter++ {
        chosen := byte('0')
        tail := s[len(s)-(n-1):] // s 的最后 n-1 个字符
        for i := 0; i < len(D); i++ {
            d := D[i]
            cand := tail + string(d) // 候选后缀 (s+d)[-n:]
            if !strings.Contains(s, cand) {
                chosen = d
                break
            }
        }
        s += string(chosen)
    }
    return s
}
