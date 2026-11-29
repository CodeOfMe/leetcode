// 728. Self Dividing Numbers
package sol

// selfDividingNumbers 返回在左闭右闭区间 [left, right] 内的所有自除数。
// 自除数是指可以被它包含的每一位数整除的数。
//
// 例如: left = 1, right = 22
// 返回值：[1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 15, 22]
func selfDividingNumbers(left int, right int) []int {
	res := []int{}
	for num := left; num <= right; num++ {
		ok := true
		for x := num; x > 0; x /= 10 {
			d := x % 10
			if d == 0 || num%d != 0 {
				ok = false
				break
			}
		}
		if ok {
			res = append(res, num)
		}
	}
	return res
}
