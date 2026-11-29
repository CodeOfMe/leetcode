// 410. Split Largest Sum of an Array
package sol

// 验证在最大子数组和不超过 mid 的前提下，分割数是否小于 m
func valid(mid int64, nums []int, m int) bool {
	var cnt, sm int64
	for _, num := range nums {
		sm += int64(num)
		if sm > mid {
			cnt++
			if cnt >= int64(m) {
				return false
			}
			sm = int64(num)
		}
	}
	return true
}

// 二分查找最小的最大子数组和
func splitArray(nums []int, m int) int {
	var mx, sum int64
	for _, x := range nums {
		if int64(x) > mx {
			mx = int64(x)
		}
		sum += int64(x)
	}
	l, h := mx, sum
	for l < h {
		mid := (l + h) / 2
		if valid(mid, nums, m) {
			h = mid
		} else {
			l = mid + 1
		}
	}
	return int(l)
}
