// 547. Number of Provinces
package sol

// 忠实移植 Python：用矩阵对角线 m[i][i] 当"是否已访问"标记，深度优先探索朋友圈。
var gM547 [][]int
var gN547 int

func explore547(i int) {
	gM547[i][i] = 0
	for j := 0; j < gN547; j++ {
		if i != j && gM547[i][j] == gM547[j][j] && gM547[j][j] == 1 {
			explore547(j)
		}
	}
}

func findCircleNum(isConnected [][]int) int {
	gM547 = isConnected
	gN547 = len(isConnected)
	res := 0
	for i := 0; i < gN547; i++ {
		if gM547[i][i] == 1 {
			explore547(i)
			res++
		}
	}
	return res
}
