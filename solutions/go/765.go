// 765. Couples Holding Hands
package sol

// 贪心：遍历每对座位 (i, i+1)。若 i 处的人与其伴侣不在 i+1，
// 就把伴侣换到 i+1，并把原来 i+1 处的人放到伴侣旧位置，交换计数加一。
func minSwapsCouples(row []int) int {
	n := len(row)
	index := make([]int, n)
	for i, v := range row {
		index[v] = i
	}

	res := 0
	for i := 0; i+1 < n; i += 2 {
		partner := row[i] + 1
		if row[i]%2 != 0 {
			partner = row[i] - 1
		}
		if row[i+1] != partner {
			f := row[i+1]
			pos := index[partner]
			row[i+1] = partner
			row[pos] = f
			index[partner] = i + 1
			index[f] = pos
			res++
		}
	}
	return res
}
