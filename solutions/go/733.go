// 733. Flood Fill
package sol

// floodFill 从 (sr, sc) 出发做广度优先搜索的洪水填充。
func floodFill(image [][]int, sr int, sc int, newColor int) [][]int {
	// 获取初始颜色和图片尺寸 - Initial color and dimensions of the image
	old := image[sr][sc]
	m, n := len(image), len(image[0])

	if old != newColor { // 如果初始颜色不等于新颜色，进行填充操作
		type pos struct{ x, y int }
		q := []pos{{sr, sc}} // 初始化队列 - Initialize queue with starting position
		for len(q) > 0 {     // 当队列不为空时循环
			cur := q[0]
			q = q[1:]
			i, j := cur.x, cur.y // 弹出队列中的元素
			image[i][j] = newColor // 将当前位置的颜色更新为新颜色

			dirs := [4][2]int{{i - 1, j}, {i + 1, j}, {i, j - 1}, {i, j + 1}}
			for _, d := range dirs { // 遍历四个方向
				x, y := d[0], d[1]
				// 检查边界条件和颜色是否匹配
				if x >= 0 && x < m && y >= 0 && y < n && image[x][y] == old {
					q = append(q, pos{x, y}) // 将符合条件的位置加入队列
				}
			}
		}
	}

	return image // 返回填充后的图像
}
