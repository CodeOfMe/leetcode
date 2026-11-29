// 1072. Flip Columns For Maximum Number of Equal Rows
package sol

// 计算在矩阵中通过翻转列操作可以使得相同的最大行数
func maxEqualRowsAfterFlips(matrix [][]int) int {
	res := 0
	// 遍历每一行
	for _, row := range matrix {
		// 获取当前行的反向序列
		inv := make([]int, len(row))
		for c, v := range row {
			inv[c] = 1 - v
		}
		// 检查当前行及其反转行在矩阵中出现的次数，并更新最大值
		cnt := 0
		for _, r := range matrix {
			if equal1072(r, row) || equal1072(r, inv) {
				cnt++
			}
		}
		if cnt > res {
			res = cnt
		}
	}
	return res
}

func equal1072(a, b []int) bool {
	if len(a) != len(b) {
		return false
	}
	for i := range a {
		if a[i] != b[i] {
			return false
		}
	}
	return true
}
