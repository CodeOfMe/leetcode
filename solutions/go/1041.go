// 1041. Robot Bounded In Circle
package sol

// isRobotBounded 模拟四遍指令集，初始朝北，回到原点则有界
func isRobotBounded(instructions string) bool {
	x, y, dx, dy := 0, 0, 0, 1
	for t := 0; t < 4; t++ {
		for _, ins := range instructions {
			switch ins {
			case 'G':
				x += dx
				y += dy
			case 'L':
				ndx := -dy
				dy = dx
				dx = ndx
			default:
				ndx := dy
				dy = -dx
				dx = ndx
			}
		}
	}
	return x == 0 && y == 0
}
