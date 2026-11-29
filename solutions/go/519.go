// 519. Random Flip Matrix
package sol

import "math/rand"

// 在 n_rows x n_cols 的矩阵中随机返回一个未使用的位置，reset 清空已用集合。
// 忠实还原 Python：反复随机取 (r,c)，直到该位置未被使用（拒绝采样）。
type Solution struct {
    rows int
    cols int
    used map[int]bool // 已用位置编码为 r*cols + c
}

func Constructor(n_rows int, n_cols int) Solution {
    return Solution{rows: n_rows, cols: n_cols, used: map[int]bool{}}
}

func (this *Solution) Flip() []int {
    for {
        r := rand.Intn(this.rows) // 随机行号（0-based）
        c := rand.Intn(this.cols) // 随机列号（0-based）
        code := r*this.cols + c
        if !this.used[code] {
            this.used[code] = true // 标记为已用
            return []int{r, c}
        }
    }
}

func (this *Solution) Reset() {
    this.used = map[int]bool{} // 清空已用集合
}
