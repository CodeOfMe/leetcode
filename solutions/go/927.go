// 927. Three Equal Parts
package sol

func threeEqualParts(A []int) []int {
	n := len(A)
	sm := 0
	for _, x := range A {
		sm += x
	}
	if sm%3 != 0 {
		return []int{-1, -1}
	}
	t := sm / 3
	if t == 0 {
		return []int{0, n - 1}
	}

	// breaks: 先放 0 占位，再依次记录 1 的下标
	breaks := []int{0}
	for i, x := range A {
		if x == 1 {
			breaks = append(breaks, i)
		}
	}

	i1, j1 := breaks[1], breaks[t]
	i2, j2 := breaks[t+1], breaks[2*t]
	i3, j3 := breaks[2*t+1], breaks[3*t]

	// 三段长度必须一致（对应 Python 切片比较）
	if j1-i1 != j2-i2 || j2-i2 != j3-i3 {
		return []int{-1, -1}
	}
	// 三段 [i1,j1] [i2,j2] [i3,j3] 必须完全相等
	l := j1 - i1
	for d := 0; d <= l; d++ {
		if !(A[i1+d] == A[i2+d] && A[i2+d] == A[i3+d]) {
			return []int{-1, -1}
		}
	}
	if i2-j1 < n-j3 || i3-j2 < n-j3 {
		return []int{-1, -1}
	}
	return []int{j1 + n - j3 - 1, j2 + n - j3}
}
