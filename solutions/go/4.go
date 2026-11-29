// 4. Median of Two Sorted Arrays
package sol

import "sort"

func findMedianSortedArrays(nums1 []int, nums2 []int) float64 {
	// 合并两个有序数组，并排序
	arr := append(append([]int{}, nums1...), nums2...)
	sort.Ints(arr)

	n := len(arr)
	if n%2 == 0 {
		// 长度为偶数，中位数是中间两个数的平均值
		return float64(arr[n/2]+arr[n/2-1]) / 2.0
	}
	// 长度为奇数，中位数是中间的那个数
	return float64(arr[n/2])
}
