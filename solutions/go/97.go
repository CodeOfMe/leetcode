// 97. Interleaving String
package sol

// 判断字符串 s1 和 s2 是否可以交错形成 s3
func isInterleave(s1, s2, s3 string) bool {
	l1, l2, l3 := len(s1), len(s2), len(s3)

	if l3 != l1+l2 { // 初步验证 s3 的长度是否合理
		return false
	}

	// 记忆化搜索，-1 表示未计算
	memo := make([][]int8, l1+1)
	for i := range memo {
		memo[i] = make([]int8, l2+1)
		for j := range memo[i] {
			memo[i][j] = -1
		}
	}

	var dfs func(i, j int) bool
	dfs = func(i, j int) bool {
		k := i + j
		if memo[i][j] != -1 {
			return memo[i][j] == 1
		}
		var ok bool
		if k >= l3 { // s3 已经匹配结束
			ok = true
		} else if i < l1 && s3[k] == s1[i] && dfs(i+1, j) { // 尝试从 s1 取字符
			ok = true
		} else if j < l2 && s3[k] == s2[j] && dfs(i, j+1) { // 尝试从 s2 取字符
			ok = true
		}
		if ok {
			memo[i][j] = 1
		} else {
			memo[i][j] = 0
		}
		return ok
	}

	return dfs(0, 0) // 从起点开始查找交错路径
}
