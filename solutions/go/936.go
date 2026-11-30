// 936. Stamping The Sequence
package sol

func okay(s, stamp string) bool {
    // 检查 s 窗口能否被 stamp 覆盖：'*' 跳过，其余必须与 stamp 相等，且至少一个真实匹配
    ret := false
    for i := 0; i < len(stamp); i++ {
        c1, c2 := s[i], stamp[i]
        if c1 == '*' { continue } else if c1 != c2 { return false } else { ret = true }
    }
    return ret
}

func movesToStamp(stamp string, target string) []int {
    n, m := len(target), len(stamp)
    t := []byte(target)
    full := make([]byte, n)
    for i := range full { full[i] = '*' }
    move, mx := 0, 10*n
    arr := []int{}
    for move < mx {
        pre := move
        for i := 0; i <= n-m; i++ {
            if okay(string(t[i:i+m]), stamp) {
                move++
                arr = append(arr, i)
                for k := 0; k < m; k++ { t[i+k] = '*' }
            }
        }
        eq := true
        for i := 0; i < n; i++ { if t[i] != '*' { eq = false; break } }
        if eq {
            // Python 是 arr = [i] + arr，头插；这里反向等价
            for a, b := 0, len(arr)-1; a < b; a, b = a+1, b-1 {
                arr[a], arr[b] = arr[b], arr[a]
            }
            return arr
        }
        if move == pre { break }
    }
    return []int{}
}
