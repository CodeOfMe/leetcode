// 840. Magic Squares In Grid
package sol

func numMagicSquaresInside(grid [][]int) int {
    res := 0
    R := len(grid)
    C := 0
    if R > 0 {
        C = len(grid[0])
    }
    for i := 0; i+2 < R; i++ {
        for j := 0; j+2 < C; j++ {
            s0 := grid[i][j] + grid[i][j+1] + grid[i][j+2]
            s1 := grid[i+1][j] + grid[i+1][j+1] + grid[i+1][j+2]
            s2 := grid[i+2][j] + grid[i+2][j+1] + grid[i+2][j+2]
            c0 := grid[i][j] + grid[i+1][j] + grid[i+2][j]
            c1 := grid[i][j+1] + grid[i+1][j+1] + grid[i+2][j+1]
            c2 := grid[i][j+2] + grid[i+1][j+2] + grid[i+2][j+2]
            d1 := grid[i][j] + grid[i+1][j+1] + grid[i+2][j+2]
            d2 := grid[i+2][j] + grid[i+1][j+1] + grid[i][j+2]
            if s0 == s1 && s1 == s2 && s2 == c0 && c0 == c1 && c1 == c2 && c2 == d1 && d1 == d2 {
                // 数字必须是 1..9 各出现一次
                seen := map[int]bool{}
                ok := true
                for a := 0; a < 3 && ok; a++ {
                    for b := 0; b < 3 && ok; b++ {
                        v := grid[i+a][j+b]
                        if v < 1 || v > 9 || seen[v] {
                            ok = false
                        } else {
                            seen[v] = true
                        }
                    }
                }
                if ok && len(seen) == 9 {
                    res++
                }
            }
        }
    }
    return res
}
