// 532. K-diff Pairs in an Array
package sol

import "math"

// 忠实移植 Python 的字典计数逻辑。用 map 记录每个数字出现次数。
func findPairs(nums []int, k int) int {
	dic := map[int]int{}
	pair := 0
	for _, num := range nums {
		mk := int64(num) - int64(k)
		pk := int64(num) + int64(k)
		_, inMinus := dic[int(mk)]
		if mk < math.MinInt32 || mk > math.MaxInt32 {
			inMinus = false
		}
		_, inPlus := dic[int(pk)]
		if pk < math.MinInt32 || pk > math.MaxInt32 {
			inPlus = false
		}
		_, hasNum := dic[num]
		cond := (inMinus || inPlus) &&
			(!hasNum || (k == 0 && dic[num] == 1)) && k >= 0
		if cond {
			if inMinus && k != 0 {
				pair++
			}
			if inPlus {
				pair++
			}
			if hasNum {
				dic[num]++
				continue
			}
		}
		if !hasNum {
			dic[num] = 1
		}
	}
	return pair
}
