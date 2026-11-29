// 481. Magical String
package sol

// 魔数串：初始 s="1"，two 交替决定追加 2 或 1；按 s[i] 决定追加个数，统计 1 的个数 cnt
func magicalString(n int) int {
	if n <= 0 {
		return 0
	}
	cnt := 0
	s := []byte("1")
	two := true
	for i := 0; i < n-1; i++ {
		if s[i] == '1' {
			cnt += 1
			if two {
				s = append(s, '2')
			} else {
				s = append(s, '1')
			}
		} else {
			if two {
				s = append(s, '2', '2')
			} else {
				s = append(s, '1', '1')
			}
		}
		two = !two
	}
	if n != 1 {
		return cnt
	}
	return 1
}
