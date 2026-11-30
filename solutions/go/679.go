// 679. 24 Game
package sol

import "math"

// 忠实还原 Python 的 BFS：状态 a，a[0]=group1（NaN 表示 None），a[1]=group2，a[2..]=rest。
func judgePoint24(nums []int) bool {
	n := len(nums)
	type state []float64
	var q []state
	for i := 0; i < n; i++ {
		a := make([]float64, n+1)
		a[0] = math.NaN()
		a[1] = float64(nums[i])
		k := 2
		for j := 0; j < n; j++ {
			if j != i {
				a[k] = float64(nums[j])
				k++
			}
		}
		q = append(q, a)
	}
	for len(q) > 0 {
		var newq []state
		for _, a := range q {
			total := len(a)
			r := total - 2
			g1, g2 := a[0], a[1]
			has1 := !math.IsNaN(g1)
			if r == 0 {
				if has1 && g1 != 0 {
					cands := []float64{g1 + g2, g1 - g2, g1 * g2}
					if g2 != 0 {
						cands = append(cands, g1/g2)
					} else {
						cands = append(cands, 0)
					}
					for _, res := range cands {
						if res >= 23.999 && res <= 24.0001 {
							return true
						}
					}
				}
				if (!has1 || g1 == 0) && g2 >= 23.999 && g2 <= 24.0001 {
					return true
				}
			}
			for i := 0; i < r; i++ {
				ri := a[2+i]
				ng2 := []float64{g2 + ri, g2 - ri, ri - g2, g2 * ri, g2 / ri}
				for _, v := range ng2 {
					b := make([]float64, total-1)
					b[0], b[1] = g1, v
					k := 2
					for j := 0; j < r; j++ {
						if j != i {
							b[k] = a[2+j]
							k++
						}
					}
					newq = append(newq, b)
				}
				if g2 != 0 {
					b := make([]float64, total-1)
					b[0], b[1] = g1, ri/g2
					k := 2
					for j := 0; j < r; j++ {
						if j != i {
							b[k] = a[2+j]
							k++
						}
					}
					newq = append(newq, b)
				}
				if has1 {
					ng1 := []float64{g1 + g2, g1 - g2, g1 * g2}
					for _, v := range ng1 {
						b := make([]float64, total-1)
						b[0], b[1] = v, ri
						k := 2
						for j := 0; j < r; j++ {
							if j != i {
								b[k] = a[2+j]
								k++
							}
						}
						newq = append(newq, b)
					}
					if g2 != 0 {
						b := make([]float64, total-1)
						b[0], b[1] = g1/g2, ri
						k := 2
						for j := 0; j < r; j++ {
							if j != i {
								b[k] = a[2+j]
								k++
							}
						}
						newq = append(newq, b)
					}
				} else {
					b := make([]float64, total-1)
					b[0], b[1] = g2, ri
					k := 2
					for j := 0; j < r; j++ {
						if j != i {
							b[k] = a[2+j]
							k++
						}
					}
					newq = append(newq, b)
				}
			}
		}
		q = newq
	}
	return false
}
