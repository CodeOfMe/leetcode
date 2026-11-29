// 1262. Greatest Sum Divisible by Three
package sol

// dp[i] 为当前选取若干数之和 mod 3 == i 的最大和；逐数转移
func maxSumDivThree(nums []int) int {
	const NEG = -1000000000
	dp := [3]int{0, NEG, NEG}
	for _, num := range nums {
		ndp := dp
		for i := 0; i < 3; i++ {
			prev := dp[((i-num)%3+3)%3]
			if prev+num > ndp[i] {
				ndp[i] = prev + num
			}
		}
		dp = ndp
	}
	return dp[0]
}
