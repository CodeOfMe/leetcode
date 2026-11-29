// 756. Pyramid Transition Matrix
package sol

// 忠实还原 Python 的 DFS：r 是当前行，q 是正在构建的下一行，i 是当前索引。
// 对每个候选字符 c：若 r[i:i+2]+c 在 allowed 中，则
//   (i==len(r)-2 且 dfs(q+c,"",0)) 或 dfs(r,q+c,i+1) 成立即返回 true。
func pyramidTransition(bottom string, allowed []string) bool {
    set := map[string]bool{}
    for _, a := range allowed {
        set[a] = true
    }
    chars := "ABCDEFG"

    var dfs func(r, q string, i int) bool
    dfs = func(r, q string, i int) bool {
        lenr := len(r)
        if lenr == 1 {
            return true // 当前行长度为 1，金字塔构建成功
        }
        for ci := 0; ci < 7; ci++ {
            c := chars[ci]
            // 组合 r[i:i+2] + c（r[i:i+2] 越界时取剩余字符）
            end := i + 2
            if end > lenr {
                end = lenr
            }
            combo := r[i:end] + string(c)
            if set[combo] {
                qc := q + string(c)
                branch := false
                if i == lenr-2 { // 最后一对：尝试用下一行 q+c 递归
                    if dfs(qc, "", 0) {
                        branch = true
                    }
                }
                if !branch && dfs(r, qc, i+1) { // 否则推进 i
                    branch = true
                }
                if branch {
                    return true
                }
            }
        }
        return false
    }
    return dfs(bottom, "", 0)
}
