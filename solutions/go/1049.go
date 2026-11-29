// 1049. Last Stone Weight II
package sol

// 子集和可达集合 DP，dp |= {a+i}；答案 min |sum - 2*i|。
func lastStoneWeightII(A []int) int {
	sumA := 0
	for _, v := range A {
		sumA += v
	}
	dp := make([]bool, sumA+1)
	dp[0] = true
	reachable := 0
	for _, a := range A {
		for i := reachable; i >= 0; i-- {
			if dp[i] {
				dp[i+a] = true
			}
		}
		reachable += a
	}
	ans := sumA
	for i := 0; i <= sumA; i++ {
		if dp[i] {
			d := sumA - 2*i
			if d < 0 {
				d = -d
			}
			if d < ans {
				ans = d
			}
		}
	}
	return ans
}
