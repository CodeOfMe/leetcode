// 164. Maximum Gap
package sol

// maximumGap 计算排序后相邻元素的最大差值（桶排序）。
func maximumGap(nums []int) int {
	if len(nums) < 2 {
		return 0
	}

	n := len(nums)
	mn, mx := nums[0], nums[0]
	for _, v := range nums {
		if v < mn {
			mn = v
		}
		if v > mx {
			mx = v
		}
	}
	// 桶大小，+1 处理极端情况（如所有数都相同）
	bSize := (mx-mn)/n + 1
	bNum := (mx-mn)/bSize + 1
	// 每个桶记录最小值和最大值，用 mn 数组记录、used 标记是否为空桶
	bMin := make([]int, bNum)
	bMax := make([]int, bNum)
	used := make([]bool, bNum)

	for _, num := range nums {
		ind := (num - mn) / bSize
		if !used[ind] {
			used[ind] = true
			bMin[ind] = num
			bMax[ind] = num
		} else {
			if num < bMin[ind] {
				bMin[ind] = num
			}
			if num > bMax[ind] {
				bMax[ind] = num
			}
		}
	}

	gap := 0
	prevMax := bMax[0]
	for i := 1; i < bNum; i++ {
		if !used[i] {
			// 空桶，与前一个桶合并（沿用上一个非空桶的最大值）
			bMin[i] = bMin[i-1]
			bMax[i] = bMax[i-1]
			continue
		}
		if bMin[i]-prevMax > gap {
			gap = bMin[i] - prevMax
		}
		prevMax = bMax[i]
	}

	return gap
}
