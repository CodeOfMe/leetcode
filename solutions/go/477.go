// 477. Total Hamming Distance
package sol

// 统计每个二进制位上 1 的个数 ones[i]，每个位贡献 ones[i]*(n-ones[i])
func totalHammingDistance(nums []int) int {
	ones := make([]int, 32)
	n := len(nums)
	for _, num := range nums {
		v := uint32(num)
		for b := 0; v > 0; b++ {
			if v&1 == 1 {
				ones[b]++
			}
			v >>= 1
		}
	}
	res := 0
	for _, one := range ones {
		res += one * (n - one)
	}
	return res
}
