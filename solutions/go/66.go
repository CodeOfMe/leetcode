// 66. Plus One
package sol

func plusOne(digits []int) []int {
	// 从末位加 1，逐位进位；若仍进位在头部补 1
	carry := 1
	for i := len(digits) - 1; i >= 0 && carry > 0; i-- {
		sum := digits[i] + carry
		digits[i] = sum % 10
		carry = sum / 10
	}
	if carry > 0 {
		digits = append([]int{1}, digits...)
	}
	return digits
}
