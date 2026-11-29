// 959. Regions Cut By Slashes
package sol

type sol959 struct {
    n   int
    cnt int
    mat [32][32][4]int
    g   []string
}

func (s *sol959) dfs(i, j, k int) {
    if !(i >= 0 && i < s.n && j >= 0 && j < s.n) || s.mat[i][j][k] != 0 {
        return
    }
    ch := s.g[i][j]
    if ch == '\\' { // 反斜杠：0,3 与 1,2 分组
        s.mat[i][j][0] = s.cnt
        s.mat[i][j][1] = s.cnt
        s.mat[i][j][2] = s.cnt
        s.mat[i][j][3] = s.cnt
        if k == 1 || k == 2 {
            s.dfs(i, j+1, 3)
            s.dfs(i+1, j, 0)
        } else {
            s.dfs(i-1, j, 2)
            s.dfs(i, j-1, 1)
        }
    } else if ch == '/' { // 正斜杠：方向组合相反
        s.mat[i][j][0] = s.cnt
        s.mat[i][j][1] = s.cnt
        s.mat[i][j][2] = s.cnt
        s.mat[i][j][3] = s.cnt
        if k == 0 || k == 3 {
            s.dfs(i, j+1, 3)
            s.dfs(i+1, j, 0)
        } else {
            s.dfs(i-1, j, 2)
            s.dfs(i, j-1, 1)
        }
    } else { // 空格：四块连通
        s.mat[i][j][0] = s.cnt
        s.mat[i][j][1] = s.cnt
        s.mat[i][j][2] = s.cnt
        s.mat[i][j][3] = s.cnt
        s.dfs(i-1, j, 2)
        s.dfs(i, j+1, 3)
        s.dfs(i+1, j, 0)
        s.dfs(i, j-1, 1)
    }
}

func regionsBySlashes(grid []string) int {
    s := &sol959{n: len(grid), g: grid}
    s.cnt = 0
    for i := 0; i < s.n; i++ {
        for j := 0; j < s.n; j++ {
            for k := 0; k < 4; k++ {
                if s.mat[i][j][k] == 0 {
                    s.cnt++
                    s.dfs(i, j, k)
                }
            }
        }
    }
    return s.cnt
}
