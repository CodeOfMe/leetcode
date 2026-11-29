// 849. Maximize Distance to Closest Person
package sol

// maxDistToClosest d[i] 记录空位 i 到最近的人的距离，-1 表示未记录
func maxDistToClosest(seats []int) int {
	n := len(seats)
	d := make([]int, n)
	for i := range d {
		d[i] = -1
	}

	l, left := 0, 0
	// 正向遍历，记录到左侧最近的人的距离
	for i, s := range seats {
		if s == 0 {
			if left == 1 {
				l++
				d[i] = l
			}
		} else {
			l, left = 0, 1
		}
	}

	r, right := 0, 0
	// 反向遍历，若右侧更近则覆盖
	for i := n - 1; i >= 0; i-- {
		if seats[i] == 0 {
			if right == 1 && (d[i] == -1 || d[i] > r) {
				r++
				d[i] = r
			}
		} else {
			r, right = 0, 1
		}
	}

	ans := 0
	for _, v := range d {
		if v > ans {
			ans = v
		}
	}
	return ans
}
