// 852. Peak Index in a Mountain Array
package sol

// peakIndexInMountainArray 找到最大值对应的索引即为峰值索引
func peakIndexInMountainArray(arr []int) int {
	mx, idx := arr[0], 0
	for i, v := range arr {
		if v > mx {
			mx = v
			idx = i
		}
	}
	return idx
}
