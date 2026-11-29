// 1089. Duplicate Zeros
package sol

// 直接在原数组上操作，不返回任何值。遍历数组并处理 0 元素的复制逻辑。
// 忠实还原 Python：先复制原数组副本，再按副本写入 arr。
func duplicateZeros(arr []int) {
	cp := append([]int(nil), arr...)
	i := 0
	for _, num := range cp {
		if i >= len(arr) {
			break
		}
		arr[i] = num
		if num == 0 {
			i++
			if i < len(arr) {
				arr[i] = num
			}
		}
		i++
	}
}
