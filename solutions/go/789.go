// 789. Escape The Ghosts
package sol

import "math"

// 你能比所有幽灵更快到达目标则成功逃脱
func escapeGhosts(ghosts [][]int, target []int) bool {
	d := math.Abs(float64(target[0])) + math.Abs(float64(target[1])) // 起点(原点)到目标的曼哈顿距离
	for _, g := range ghosts {
		// 任一幽灵能在你之前或同时到达目标，则失败
		if math.Abs(float64(g[0]-target[0]))+math.Abs(float64(g[1]-target[1])) <= d {
			return false
		}
	}
	return true
}
