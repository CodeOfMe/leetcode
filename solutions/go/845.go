// 845. Longest Mountain in Array
package sol

// 枚举山顶 i（比左右邻居都大），向两侧扩展找边界，更新最长山脉长度。
func longestMountain(arr []int) int {
	res := 0
	n := len(arr)
	for i := 1; i+1 < n; i++ {
		if arr[i] > arr[i-1] && arr[i] > arr[i+1] {
			l, r := i, i
			for l > 0 && arr[l] > arr[l-1] { // 向左找递增起点
				l--
			}
			for r+1 < n && arr[r] > arr[r+1] { // 向右找递减终点
				r++
			}
			if r-l+1 > res {
				res = r - l + 1
			}
		}
	}
	return res
}
