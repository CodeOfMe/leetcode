// 730. Count Different Palindromic Subsequences
package sol

// countPalindromicSubsequences 计数回文子序列。
func countPalindromicSubsequences(S string) int {
	// 设置模数和缓存字典以避免重复计算
	const mod = 1000000007
	memo := map[[2]int]int{}

	var dfs func(i, j int) int
	dfs = func(i, j int) int {
		// 如果子问题已经解决过，则直接返回结果
		key := [2]int{i, j}
		if _, ok := memo[key]; !ok {
			cnt := 0

			// 遍历'a', 'b', 'c', 'd'四个字符，尝试找到它们在当前子串中的位置
			for _, x := range "abcd" {
				// 找到第一个和最后一个 x 的位置
				l, r := -1, -1
				for k := i; k <= j; k++ {
					if S[k] == byte(x) {
						l = k
						break
					}
				}
				if l == -1 {
					// 没有找到对应字符时跳过此次迭代
					continue
				}
				for k := j; k >= i; k-- {
					if S[k] == byte(x) {
						r = k
						break
					}
				}

				// 如果左右边界不同，说明有内部子序列，则递归计算中间部分的回文数并加2（包含边界）
				if l != r {
					cnt += dfs(l+1, r-1) + 2
				} else {
					// 如果左右边界相同，直接计数+1
					cnt += 1
				}
			}

			memo[key] = cnt % mod
		}
		return memo[key]
	}

	// 从整个字符串的两端开始递归计算回文子序列数
	return dfs(0, len(S)-1)
}
