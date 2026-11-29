// 1061. Lexicographically Smallest Equivalent String
package sol

// 并查集父节点数组，root 返回给定字符对应的最小等价类代表字母
var parent1061 [26]int

func root1061(c int) int {
	if parent1061[c] == c {
		return c
	}
	return root1061(parent1061[c])
}

func smallestEquivalentString(A string, B string, S string) string {
	// 初始化每个小写字母为其自身父节点
	for i := 0; i < 26; i++ {
		parent1061[i] = i
	}

	// 遍历字符串 A 和 B，合并它们对应的等价类
	for k := 0; k < len(A); k++ {
		p1 := root1061(int(A[k] - 'a'))
		p2 := root1061(int(B[k] - 'a'))
		if p1 <= p2 {
			parent1061[p2] = p1 // 较大等价类的根指向较小等价类的根
		} else {
			parent1061[p1] = p2
		}
	}

	// 遍历字符串 S，返回每个字符对应的最小等价类代表字母构成的新字符串
	res := []byte(S)
	for i := 0; i < len(res); i++ {
		res[i] = byte(root1061(int(res[i]-'a')) + 'a')
	}
	return string(res)
}
