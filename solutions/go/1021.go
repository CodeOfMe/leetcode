// 1021. Remove Outermost Parentheses
package sol

// removeOuterParentheses 逐字符扫描，左右括号数相等得到一个原子，去掉其最外层括号。
func removeOuterParentheses(S string) string {
    l, r := 0, 0
    var res []byte
    curStart := 0
    for i := 0; i < len(S); i++ {
        s := S[i]
        if s == '(' {
            l++
        } else if s == ')' {
            r++
        }
        if l == r {
            // 原子为 S[curStart..i]，去掉首尾追加 S[curStart+1 .. i-1]
            res = append(res, S[curStart+1:i]...)
            curStart = i + 1
        }
    }
    return string(res)
}
