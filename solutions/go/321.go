// 321. Create Maximum Number
package sol

// lexCmp 比较 a[i:] 与 b[j:] 的字典序，返回 >=0 表示 a[i:] >= b[j:]
func lexCmp(a []int, i int, b []int, j int) int {
	for i < len(a) && j < len(b) {
		if a[i] > b[j] {
			return 1
		}
		if a[i] < b[j] {
			return -1
		}
		i++
		j++
	}
	if i < len(a) {
		return 1 // 前缀相同，更长者更大
	}
	if j < len(b) {
		return -1
	}
	return 0
}

// makeArr 从 arr 贪心选出长度为 l 的最大字典序子序列
func makeArr(arr []int, l int) []int {
	n := len(arr)
	res := make([]int, 0, l)
	i := 0
	for r := l - 1; r >= 0; r-- {
		end := n - r // 搜索窗口 [i, end)，保证后面还够选 r 个
		best := i
		for j := i + 1; j < end; j++ {
			if arr[j] > arr[best] {
				best = j // 严格 > 保证并列时取最左
			}
		}
		res = append(res, arr[best])
		i = best + 1
	}
	return res
}

// mergeArr 合并两个数组，使结果字典序最大
func mergeArr(a, b []int) []int {
	res := make([]int, 0, len(a)+len(b))
	i, j := 0, 0
	for i < len(a) && j < len(b) {
		if lexCmp(a, i, b, j) >= 0 {
			res = append(res, a[i])
			i++
		} else {
			res = append(res, b[j])
			j++
		}
	}
	for i < len(a) {
		res = append(res, a[i])
		i++
	}
	for j < len(b) {
		res = append(res, b[j])
		j++
	}
	return res
}

// maxNumber 枚举从 nums1 取 m 个、从 nums2 取 k-m 个的所有组合，取最大
func maxNumber(nums1 []int, nums2 []int, k int) []int {
	var best []int
	hasBest := false
	for m := 0; m <= k; m++ {
		if m > len(nums1) || k-m > len(nums2) {
			continue
		}
		a1 := makeArr(nums1, m)
		a2 := makeArr(nums2, k-m)
		merged := mergeArr(a1, a2)
		if !hasBest || lexCmp(merged, 0, best, 0) > 0 {
			best = merged
			hasBest = true
		}
	}
	return best
}
