// 741. Cherry Pickup
package sol

// 两个机器人从 (0,0) 同时走到 (n-1,n-1)，每步各自向右或向下。
// 用四维记忆化 dp(i1,j1,i2,j2) 还原 Python 的递归搜索。
func cherryPickup(grid [][]int) int {
    n := len(grid)
    // 右下角为 -1 直接返回 0
    if grid[n-1][n-1] == -1 {
        return 0
    }
    // memo 用 map 存四维状态
    memo := map[[4]int]int{}
    var dp func(i1, j1, i2, j2 int) int
    dp = func(i1, j1, i2, j2 int) int {
        // 越界或遇到 -1
        if i1 == n || j1 == n || i2 == n || j2 == n {
            return -1
        }
        if grid[i1][j1] == -1 || grid[i2][j2] == -1 {
            return -1
        }
        key := [4]int{i1, j1, i2, j2}
        if v, ok := memo[key]; ok {
            return v
        }
        // 同时到达终点
        if i1 == n-1 && i2 == n-1 && j1 == n-1 && j2 == n-1 {
            return grid[n-1][n-1]
        }
        // 四种移动取最大
        mx := dp(i1+1, j1, i2+1, j2)
        for _, v := range []int{dp(i1+1, j1, i2, j2+1), dp(i1, j1+1, i2+1, j2), dp(i1, j1+1, i2, j2+1)} {
            if v > mx {
                mx = v
            }
        }
        out := 0
        if mx == -1 {
            out = -1
        } else if i1 == i2 && j1 == j2 {
            out = mx + grid[i1][j1] // 同格只算一次
        } else {
            out = mx + grid[i1][j1] + grid[i2][j2]
        }
        memo[key] = out
        return out
    }
    if ans := dp(0, 0, 0, 0); ans > 0 {
        return ans
    }
    return 0
}
