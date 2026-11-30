// 335. Self Crossing
package sol

// 判断路径是否会自相交
func isSelfCrossing(x []int) bool {
	// b,c,d,e,f 滚动记录前几段长度
	b, c, d, e, f := 0, 0, 0, 0, 0
	for _, a := range x {
		if d >= b && b > 0 {
			if a >= c {
				return true
			}
			if a >= c-e && c-e >= 0 && f >= d-b {
				return true
			}
		}
		b, c, d, e, f = a, b, c, d, e
	}
	return false
}
