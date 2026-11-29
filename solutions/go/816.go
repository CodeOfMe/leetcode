// 816. Ambiguous Coordinates
package sol

// 合法整数：长度为 1，或长度大于 1 且首位不是 '0'
func properInt(s string) bool {
    return (len(s) > 1 && s[0] != '0') || len(s) == 1
}

// 合法小数：末位不是 '.' 或 '0'，且整数部分（前 i 个字符）是合法整数
func properFloat(s string, i int) bool {
    last := s[len(s)-1]
    return last != '.' && last != '0' && properInt(s[:i])
}

func ambiguousCoordinates(S string) []string {
    s := S[1 : len(S)-1] // 去掉首尾括号
    res := map[string]bool{}
    for i := 0; i < len(s); i++ {
        n1, n2 := s[:i+1], s[i+1:]
        p1, p2 := properInt(n1), properInt(n2)
        if p1 && p2 {
            res["("+n1+", "+n2+")"] = true
        }
        for j := 0; j < len(n1); j++ {
            for k := 0; k < len(n2); k++ {
                n1f := n1[:j+1] + "." + n1[j+1:]
                n2f := n2[:k+1] + "." + n2[k+1:]
                p1f := properFloat(n1f, j+1)
                p2f := properFloat(n2f, k+1)
                if p1f && p2f {
                    res["("+n1f+", "+n2f+")"] = true
                }
                if p1f && p2 {
                    res["("+n1f+", "+n2+")"] = true
                }
                if p1 && p2f {
                    res["("+n1+", "+n2f+")"] = true
                }
            }
        }
    }
    out := make([]string, 0, len(res))
    for k := range res {
        out = append(out, k)
    }
    return out
}
