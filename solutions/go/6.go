// 6. Zigzag Conversion
package sol

func convert(s string, numRows int) string {
	n := len(s)
	// 如果行数为 1 或大于等于字符串长度，则直接返回原字符串
	if numRows == 1 || numRows >= n {
		return s
	}

	res := make([][]byte, numRows) // res[r] 保存第 r 行的字符
	row, direction := 0, -1        // 行索引与方向
	for i := 0; i < n; i++ {
		res[row] = append(res[row], s[i]) // 将当前字符添加到对应行
		if row == 0 || row == numRows-1 {
			direction *= -1 // 到达顶/底行时反向
		}
		row += direction
	}

	var out []byte
	for _, t := range res {
		out = append(out, t...) // 将各行拼接成一个完整字符串
	}
	return string(out)
}
