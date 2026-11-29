// 1037. Valid Boomerang
package sol

// 三点共线的判定：用叉积（等价于斜率不相等），避免除法。
// (p0.x - p1.x) * (p0.y - p2.y) != (p0.x - p2.x) * (p0.y - p1.y) 则不共线。
func isBoomerang(p [][]int) bool {
	a := (p[0][0]-p[1][0]) * (p[0][1] - p[2][1])
	b := (p[0][0]-p[2][0]) * (p[0][1] - p[1][1])
	return a != b
}
