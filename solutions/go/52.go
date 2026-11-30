// 52. N-Queens II
package sol

func totalNQueens(n int) int {
	// dfs 计算 n×n 棋盘上互不冲突的皇后放置方法总数
	res := 0
	l := make([]int, n)
	r := make([]int, n)
	m := make([]int, n)

	var dfs func(i int)
	dfs = func(i int) {
		if i == n {
			res += 1
			return
		}
		// 更新左斜线掩码状态：整体左移并补 0
		for j := 0; j < n-1; j++ {
			l[j] = l[j+1]
		}
		l[n-1] = 0
		// 更新右斜线掩码状态：整体右移并补 0
		for j := n - 1; j > 0; j-- {
			r[j] = r[j-1]
		}
		r[0] = 0

		for j := 0; j < n; j++ {
			if m[j] == 0 && l[j] == 0 && r[j] == 0 {
				m[j] = 1
				l[j] = 1
				r[j] = 1
				dfs(i + 1)
				m[j] = 0
				l[j] = 0
				r[j] = 0
			}
		}
	}
	dfs(0)
	return res
}
