// 1093. Statistics from a Large Sample
package sol

// bisectRight1093：返回第一个使 acc[idx] > x 的下标（等价 Python 的 bisect.bisect）
func bisectRight1093(acc []int64, x int64) int {
	lo, hi := 0, len(acc)
	for lo < hi {
		mid := (lo + hi) / 2
		if acc[mid] <= x {
			lo = mid + 1
		} else {
			hi = mid
		}
	}
	return lo
}

// 计算统计量：最小值、最大值、均值、中位数和众数。返回 5 个 float64。
func sampleStats(count []int) []float64 {
	n := len(count)
	// 累积计数 acc，用于计算均值、中位数
	acc := make([]int64, n)
	var run int64 = 0
	for i := 0; i < n; i++ {
		run += int64(count[i])
		acc[i] = run
	}
	total := acc[n-1]

	// 构造有效数据 arr = [(i, count[i])]，并计算均值与众数
	var meanNum float64 = 0 // sum(i * c)
	minVal, maxVal := -1, -1
	var modeCnt int64 = -1
	modeVal := 0
	for i := 0; i < n; i++ {
		if count[i] == 0 {
			continue
		}
		if minVal == -1 {
			minVal = i
		}
		maxVal = i
		meanNum += float64(i) * float64(count[i])
		// 众数取出现次数最多的数值（Python max 取首个最大，等价于严格大于才更新）
		if int64(count[i]) > modeCnt {
			modeCnt = int64(count[i])
			modeVal = i
		}
	}

	mean := meanNum / float64(total)

	// 中位数：在累积计数数组中找两个中间位置的索引（bisect_right）
	m1 := bisectRight1093(acc, (total-1)/2)
	m2 := bisectRight1093(acc, total/2)

	return []float64{float64(minVal), float64(maxVal), mean, float64(m1+m2) / 2.0, float64(modeVal)}
}
