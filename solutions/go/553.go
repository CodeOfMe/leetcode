// 553. Optimal Division
package sol

import "strconv"
import "strings"

// 给定除法表达式，加括号使结果最大。规律：a/(b/c/d/...) 最大，故把除首元素外的全部包进括号
func optimalDivision(nums []int) string {
	n := len(nums)
	// 只有一个数字，直接返回其字符串形式
	if n == 1 {
		return strconv.Itoa(nums[0])
	}
	// 两个数字，直接 a/b
	if n == 2 {
		return strconv.Itoa(nums[0]) + "/" + strconv.Itoa(nums[1])
	}
	// 长度大于 2：a/(b/c/d/...)
	parts := make([]string, 0, n-1)
	for i := 1; i < n; i++ {
		parts = append(parts, strconv.Itoa(nums[i]))
	}
	return strconv.Itoa(nums[0]) + "/(" + strings.Join(parts, "/") + ")"
}
