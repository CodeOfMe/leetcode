// 54. Spiral Matrix
package sol

// 递归 DFS 模拟螺旋遍历，seen 记录已访问格子
func spiralOrder(matrix [][]int) []int {
	res := []int{}
	if len(matrix) == 0 {
		return res
	}
	m, n := len(matrix), len(matrix[0])
	seen := make([][]bool, m)
	for i := range seen {
		seen[i] = make([]bool, n)
	}

	var dfs func(i, j int, d byte)
	dfs = func(i, j int, d byte) {
		seen[i][j] = true
		res = append(res, matrix[i][j])

		if d == 'r' { // 右
			if j+1 < n && !seen[i][j+1] {
				dfs(i, j+1, d)
			} else if i+1 < m && !seen[i+1][j] { // 下
				dfs(i+1, j, 'd')
			}
		} else if d == 'd' { // 下
			if i+1 < m && !seen[i+1][j] {
				dfs(i+1, j, d)
			} else if j-1 >= 0 && !seen[i][j-1] { // 左
				dfs(i, j-1, 'l')
			}
		} else if d == 'l' { // 左
			if j-1 >= 0 && !seen[i][j-1] {
				dfs(i, j-1, d)
			} else if i-1 >= 0 && !seen[i-1][j] { // 上
				dfs(i-1, j, 'u')
			}
		} else { // 上
			if i-1 >= 0 && !seen[i-1][j] {
				dfs(i-1, j, d)
			} else if j+1 < n && !seen[i][j+1] {
				dfs(i, j+1, 'r')
			}
		}
	}

	dfs(0, 0, 'r') // 从 (0,0) 开始，初始方向为右
	return res
}
