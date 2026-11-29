// 854. K-Similar Strings
package sol

// kSimilarity 深搜 + 剪枝：每次找第一个不匹配位置 i，尝试把满足条件的 s[j] 换到 i
type node854 struct {
	i, cnt int
	s      []byte
}

func kSimilarity(s1 string, s2 string) int {
	n := len(s1)
	b := []byte(s2)
	// 栈，初始 (i=0, cnt=0, s=s1)
	stack := []node854{{0, 0, []byte(s1)}}

	k := int(^uint(0) >> 1) // 最大值，对应 float("inf")
	for len(stack) > 0 {
		cur := stack[len(stack)-1]
		stack = stack[:len(stack)-1]
		i, cnt, s := cur.i, cur.cnt, cur.s

		// 找到与 b 当前位置字符不同的第一个位置 i
		for i < n && s[i] == b[i] {
			i++
		}
		if i == n {
			if cnt < k {
				k = cnt
			}
		} else {
			// 寻找可交换位置 j：s[j] == b[i] 且 s[j] != b[j]
			for j := i + 1; j < n; j++ {
				if s[j] == b[i] && s[j] != b[j] {
					ls := make([]byte, n)
					copy(ls, s)
					ls[i], ls[j] = ls[j], ls[i]
					stack = append(stack, node854{i + 1, cnt + 1, ls})
				}
			}
		}
	}
	return k
}
