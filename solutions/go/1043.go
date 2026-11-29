// 1043. Partition Array for Maximum Sum
package sol

func maxSumAfterPartitioning(A []int, K int) int {
	N := len(A)
	dp := make([]int, N+K)
	for i := 0; i < N; i++ {
		curMax := 0
		for k := 1; k <= K && k <= i+1; k++ {
			if A[i-k+1] > curMax {
				curMax = A[i-k+1]
			}
			prev := 0
			if i-k >= 0 {
				prev = dp[i-k] // Python dp[-1]=0
			}
			cand := prev + curMax*k
			if cand > dp[i] {
				dp[i] = cand
			}
		}
	}
	return dp[N-1]
}
