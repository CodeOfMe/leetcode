// 874. Walking Robot Simulation
package sol

// robotSim 方向 下/左/上/右，d 为当前方向索引；障碍物用 map 查找
func robotSim(commands []int, obstacles [][]int) int {
	dirs := [4][2]int{{-1, 0}, {0, -1}, {1, 0}, {0, 1}}
	obs := map[[2]int]bool{}
	for _, o := range obstacles {
		obs[[2]int{o[0], o[1]}] = true
	}

	i, j, d, mx := 0, 0, 3, 0
	for _, command := range commands {
		if command == -2 { // 右转
			d = (d + 1) % 4
		} else if command == -1 { // 左转
			d = (d - 1 + 4) % 4
		} else {
			x, y := dirs[d][0], dirs[d][1]
			for command > 0 && !obs[[2]int{i + x, j + y}] {
				i += x
				j += y
				command--
			}
		}
		if dist := i*i + j*j; dist > mx {
			mx = dist
		}
	}
	return mx
}
