// 784. Letter Case Permutation
package sol

import "strings"

// BFS：bfs 保存当前生成的所有大小写组合，逐字符扩展
func letterCasePermutation(S string) []string {
	bfs := []string{""}
	for _, c := range S {
		var next []string
		if c >= '0' && c <= '9' {
			// 数字：直接追加到每个已有组合之后
			for _, s := range bfs {
				next = append(next, s+string(c))
			}
		} else {
			// 字母：生成小写与大写两种可能
			lo := strings.ToLower(string(c))
			up := strings.ToUpper(string(c))
			for _, s := range bfs {
				next = append(next, s+lo)
			}
			for _, s := range bfs {
				next = append(next, s+up)
			}
		}
		bfs = next
	}
	return bfs
}
