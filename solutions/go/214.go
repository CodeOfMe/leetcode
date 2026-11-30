// 214. Shortest Palindrome
package sol

func shortestPalindrome(s string) string {
    n := len(s)
    pre := ""
    // Python: for i in range(1, len(s)//2 + 2)
    maxI := n/2 + 1
    for i := 1; i <= maxI; i++ {
        plen := i
        if plen > n {
            plen = n
        } // len(s[:i]) = min(i, n)
        // s[:i][::-1][j] = s[plen-1-j]
        // 分支1: s[i-1:].startswith(s[:i][::-1])
        ok := false
        pos := i - 1
        if pos >= 0 && n-pos >= plen {
            ok = true
            for j := 0; j < plen; j++ {
                if s[pos+j] != s[plen-1-j] {
                    ok = false
                    break
                }
            }
        }
        if ok {
            pre = revSuffix(s, 2*i-1)
        } else {
            ok = false
            pos = i
            if n-pos >= plen {
                ok = true
                for j := 0; j < plen; j++ {
                    if s[pos+j] != s[plen-1-j] {
                        ok = false
                        break
                    }
                }
            }
            if ok {
                pre = revSuffix(s, 2*i)
            }
        }
    }
    return pre + s
}

// revSuffix 模拟 s[k:][::-1]，k 越界返回空串
func revSuffix(s string, k int) string {
    n := len(s)
    if k >= n {
        return ""
    }
    out := []byte{}
    for t := n - 1; t >= k; t-- {
        out = append(out, s[t])
    }
    return string(out)
}
