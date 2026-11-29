// 77. Combinations
package sol

// 忠实还原 Python 的 BFS 式逐数字扩展：维护当前组合集合，
// 每加入一个数字 num，就把 num 追加到所有长度 < k 的已有组合后面。
func combine(n int, k int) [][]int {
    bfs := [][]int{{}}   // 初始一个空组合
    for num := 1; num <= n; num++ {
        base := len(bfs)
        for i := 0; i < base; i++ {
            if len(bfs[i]) < k {
                arr := make([]int, len(bfs[i]), len(bfs[i])+1)
                copy(arr, bfs[i])
                arr = append(arr, num)
                bfs = append(bfs, arr)
            }
        }
    }
    res := [][]int{}
    for _, arr := range bfs {
        if len(arr) == k {
            res = append(res, arr)
        }
    }
    return res
}
