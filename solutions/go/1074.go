// 1074. Number of Submatrices That Sum to Target
package sol

func numSubmatrixSumTarget(matrix [][]int, target int) int {
	n := len(matrix[0])

	// 对每一行进行前缀和优化
	for _, row := range matrix {
		for i := 1; i < n; i++ {
			row[i] += row[i-1]
		}
	}

	res := 0
	// 遍历所有可能的子矩阵列范围
	for left := 0; left < n; left++ {
		for right := left; right < n; right++ {
			c := map[int]int{0: 1} // 哈希表记录前缀和出现的次数
			cur := 0               // 当前子矩阵的累计和

			// 遍历所有行
			for _, row := range matrix {
				// 计算当前子矩形单行的和
				cur += row[right]
				if left > 0 {
					cur -= row[left-1]
				}
				// 利用哈希表快速查找是否存在满足条件的前缀和
				res += c[cur-target]
				c[cur]++ // 更新哈希表
			}
		}
	}
	return res
}
