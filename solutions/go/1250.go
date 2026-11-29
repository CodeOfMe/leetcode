// 1250. Check If It Is a Good Array
package sol

// 求全数组 GCD；GCD 为 1 则存在整数组合使和为 1（贝祖定理）
func isGoodArray(nums []int) bool {
	g := 0
	for _, x := range nums {
		g = gcd(g, x)
	}
	return g == 1
}

func gcd(a, b int) int {
	for b != 0 {
		a, b = b, a%b
	}
	return a
}
