// 1000. 合并 K 堆石子的最小成本 (Minimum Cost to Merge Stones)
package sol

import "math"

// mergeStones1000 每次合并连续 K 堆，返回合并为一堆的最小代价，无法则 -1
func mergeStones1000(stones []int, k int) int {
	n := len(stones)
	if (n-1)%(k-1) != 0 {
		return -1 // 无法合并为一堆
	}

	prefix := make([]int, n+1)
	for i := 0; i < n; i++ {
		prefix[i+1] = prefix[i] + stones[i]
	}

	// memo[i][j] 缓存区间 [i, j] 的最小代价，-1 表示未计算
	memo := make([][]int, n)
	for i := range memo {
		memo[i] = make([]int, n)
		for j := range memo[i] {
			memo[i][j] = -1
		}
	}

	var dp func(i, j int) int
	dp = func(i, j int) int {
		if j-i+1 < k {
			return 0 // 区间长度小于 K，无需合并
		}
		if memo[i][j] != -1 {
			return memo[i][j]
		}
		res := math.MaxInt32
		// 枚举分割点，步长 K-1
		for mid := i; mid < j; mid += k - 1 {
			v := dp(i, mid) + dp(mid+1, j)
			if v < res {
				res = v
			}
		}
		// 若区间可完全合并成一堆，则加上区间总和
		if (j-i)%(k-1) == 0 {
			res += prefix[j+1] - prefix[i]
		}
		memo[i][j] = res
		return res
	}

	return dp(0, n-1)
}
