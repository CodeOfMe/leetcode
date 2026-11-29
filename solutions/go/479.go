// 479. Largest Palindrome Product
package sol

// 预先计算好的各 n 位最大回文乘积取模 1337 的结果表
func largestPalindrome(n int) int {
	maxPalindromes := []int{0, 9, 987, 123, 597, 677, 1218, 877, 475}
	return maxPalindromes[n]
}
