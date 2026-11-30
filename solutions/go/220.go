// 220. Contains Duplicate III
package sol

import "math"

// 桶哈希：桶宽为 t+1，检查当前桶与相邻桶内是否存在差值 <= t 的元素
func containsNearbyAlmostDuplicate(nums []int, k int, t int) bool {
	if t < 0 {
		return false
	}
	d := map[int64]int64{} // 桶号 -> 桶内数值
	w := int64(t) + 1
	for i, v := range nums {
		x := int64(v)
		m := int64(math.Floor(float64(x) / float64(w))) // 对齐 Python 的向下取整
		if _, ok := d[m]; ok {
			return true
		}
		if pv, ok := d[m-1]; ok && x-pv <= int64(t) {
			return true
		}
		if pv, ok := d[m+1]; ok && pv-x <= int64(t) {
			return true
		}
		d[m] = x
		if i >= k {
			old := int64(math.Floor(float64(int64(nums[i-k])) / float64(w)))
			delete(d, old)
		}
	}
	return false
}
