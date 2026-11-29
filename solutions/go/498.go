// 498. Diagonal Traverse
package sol

func findDiagonalOrder(mat [][]int) []int {
    // 双指针模拟对角线遍历，方向 d 控制转折。
    n := len(mat)
    m := 0
    if n > 0 {
        m = len(mat[0])
    }
    res := []int{}
    i, j, d := 0, 0, 1
    for i < n && j < m {
        res = append(res, mat[i][j])
        if (j+1 < m && (i == 0 && d == 1)) || (i == n-1 && d == -1) {
            j++
            d = -d
        } else if (i+1 < n && (j == 0 && d == -1)) || (j == m-1 && d == 1) {
            i++
            d = -d
        } else if d == 1 {
            i--
            j++
        } else {
            i++
            j--
        }
    }
    return res
}
