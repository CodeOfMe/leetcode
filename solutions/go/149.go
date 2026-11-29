// 149. Max Points on a Line
package sol

// maxPoints 计算共线直线上最多的点数。
// 使用约化斜率 (dx/g, dy/g) 作为键，与垂直线标记，忠实还原算法。
func maxPoints(points [][]int) int {
	m := map[[2]int]int{}   // 斜率计数
	res := 0                // 最大点数
	roots := map[[2]int]bool{} // 已访问点集
	ver := [2]int{0, 1}    // 垂直线标记 (约化斜率首元恒非零，[0,1] 不与任何真实斜率冲突)

	gcd := func(a, b int) int {
		if a < 0 {
			a = -a
		}
		for b != 0 {
			a, b = b, a%b
		}
		return a
	}

	for i, p1 := range points {
		k := [2]int{p1[0], p1[1]}
		if !roots[k] {
			roots[k] = true
			// 清空字典，重新计算斜率
			m = map[[2]int]int{}
			dup := 0 // 重复点数
			path := 0
			for j, p2 := range points {
				if i != j {
					dy := p1[1] - p2[1]
					dx := p1[0] - p2[0]
					var cur [2]int
					if dx == 0 {
						if dy == 0 { // 两点重合，为重复点
							dup++
							continue
						}
						cur = ver // 垂直线标记
					} else {
						g := gcd(dy, dx)
						cur = [2]int{dx / g, dy / g}
					}
					m[cur] = m[cur] + 1 // 更新斜率计数
					if m[cur] > path {
						path = m[cur]
					}
				}
			}
			// 计算当前点下的最大点数，并更新全局结果
			if path+dup+1 > res {
				res = path + dup + 1
			}
		}
	}
	return res
}
