// 777. Swap Adjacent in LR String
package sol

func canTransform(start string, end string) bool {
	// 判断能否通过平移 'L' 和 'R' 字符把 start 变成 end。
	// 分别记录 'L' 和 'R' 在两个串里的下标，再按移动规则校验。

	// 用 map 存储 'L' 和 'R' 各自出现的下标位置
	s := map[byte][]int{}
	e := map[byte][]int{}
	// 提取不含 'X' 的字符序列，同时记录 'L'/'R' 的位置
	var newS, newE []byte
	for i := 0; i < len(start); i++ {
		if start[i] != 'X' {
			newS = append(newS, start[i])
			s[start[i]] = append(s[start[i]], i)
		}
	}
	for i := 0; i < len(end); i++ {
		if end[i] != 'X' {
			newE = append(newE, end[i])
			e[end[i]] = append(e[end[i]], i)
		}
	}

	// 先保证非 'X' 序列一致且 'L'、'R' 数量相等
	if string(newS) == string(newE) && len(s['L']) == len(e['L']) && len(s['R']) == len(e['R']) {
		ok := true
		// 'R' 只能向右移动，start 中的下标应不大于 end 中的下标
		for i := 0; i < len(s['R']); i++ {
			if s['R'][i] > e['R'][i] {
				ok = false
				break
			}
		}
		// 'L' 只能向左移动，start 中的下标应不小于 end 中的下标
		for i := 0; ok && i < len(s['L']); i++ {
			if s['L'][i] < e['L'][i] {
				ok = false
			}
		}
		if ok {
			return true
		}
	}
	return false
}
