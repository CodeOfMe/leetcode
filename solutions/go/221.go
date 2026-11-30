// 221. Maximal Square
package sol

// maximalSquare 忠实移植 Python：原算法把字符单元原地转成整数并复用，这里用 int 工作网格模拟。
func maximalSquare(matrix [][]byte) int {
	rows := len(matrix)
	if rows == 0 {
		return 0
	}
	cols := len(matrix[0])
	g := make([][]int, rows)
	for i := 0; i < rows; i++ {
		g[i] = make([]int, cols)
		for j := 0; j < cols; j++ {
			g[i][j] = int(matrix[i][j] - '0')
		}
	}

	res, count := 0, 0
	for i := 0; i < rows; i++ {
		for j := 0; j < cols; j++ {
			if g[i][j] != 0 {
				count = 1
				if j > 0 && g[i][j-1] != 0 {
					g[i][j] += g[i][j-1]
				}
				if i-1 >= 0 && g[i-1][j] != 0 {
					k := i - 1
					currmin := 1 << 30 // 模拟 curr 列表的 min
					for k >= 0 && k >= i-g[i][j]+1 && g[k][j] != 0 {
						if g[k][j] >= count+1 {
							if g[k][j] < currmin {
								currmin = g[k][j]
							}
							if currmin >= count+1 {
								count++
							}
						} else {
							break
						}
						k--
					}
				}
				if count*count > res {
					res = count * count
				}
			}
		}
	}
	return res
}
