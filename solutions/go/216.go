// 216. Combination Sum III
package sol

// Python 用队列 pop(0)（FIFO 广度优先）：状态 (sm, path, index, k)
type st struct {
    sm, kv, index int
    path          []int
}

func combinationSum3(k int, n int) [][]int {
    res := [][]int{}
    queue := []st{{0, k, 0, []int{}}}
    for len(queue) > 0 {
        cur := queue[0]
        queue = queue[1:]
        for i := cur.index; i < 9; i++ {
            v := i + 1 // nums[i]
            if cur.sm+v < n && cur.kv > 0 {
                np := append([]int{}, cur.path...)
                np = append(np, v)
                queue = append(queue, st{cur.sm + v, cur.kv - 1, i + 1, np})
            } else if cur.sm+v == n && cur.kv == 1 {
                cp := append([]int{}, cur.path...)
                cp = append(cp, v)
                res = append(res, cp)
            }
        }
    }
    return res
}
