// 885. Spiral Matrix III
package sol

func spiralMatrixIII(r int, c int, r0 int, c0 int) [][]int {
    // 方向：上、右、下、左
    direct := [4][2]int{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}
    res := [][]int{{r0, c0}} // 起点
    n := r * c
    l, ind := 1, 1
    for len(res) < n {
        for t := 0; t < 2; t++ { // 每层两个方向
            for s := 0; s < l; s++ {
                r0 += direct[ind][0]
                c0 += direct[ind][1]
                if r0 >= 0 && r0 < r && c0 >= 0 && c0 < c {
                    res = append(res, []int{r0, c0})
                }
            }
            ind = (ind + 1) % 4 // 换方向
        }
        l++ // 步长增加
    }
    return res
}
