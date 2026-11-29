// 1222. Queens That Can Attack the King
package sol

// queensAttacktheKing 返回能直接攻击到 king 的皇后坐标列表
func queensAttacktheKing(queens [][]int, king []int) [][]int {
    // 将所有皇后的坐标编码进集合 q 以 O(1) 时间复杂度查找
    q := map[int]bool{}
    for _, v := range queens {
        q[v[0]*8+v[1]] = true
    }

    var res [][]int // 存储结果

    // dfs：从 (r,c) 出发沿方向 (dr,dc) 前进，遇到的第一个皇后即为可攻击者
    var dfs func(dr, dc, r, c int)
    dfs = func(dr, dc, r, c int) {
        // 确保在棋盘范围内
        for r >= 0 && r <= 7 && c >= 0 && c <= 7 {
            if q[r*8+c] { // 检查当前位置是否是皇后的位置
                res = append(res, []int{r, c}) // 添加结果并结束搜索
                break
            }
            r += dr // 向指定方向移动一行
            c += dc // 向指定方向移动一列
        }
    }

    // 遍历 8 个可能的方向，从 king 的位置开始搜索
    dirs := [][2]int{{-1, -1}, {-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}}
    for _, d := range dirs {
        dfs(d[0], d[1], king[0], king[1])
    }
    return res
}
