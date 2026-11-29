// 1044. Longest Duplicate Substring
package sol

// 二分长度 + 滚动哈希（Rabin-Karp），与 Python 思路一致。
// Python 用 mod 2^63-1，这里用 uint64 自然溢出（mod 2^64）等价。
func longestDupSubstring(S string) string {
	A := []byte(S)
	n := len(A)

	// test 返回是否存在长度 L 的重复子串，以及起点
	test := func(L int) (int, bool) {
		var p uint64 = 1
		for i := 0; i < L; i++ {
			p *= 26
		}
		var cur uint64 = 0
		for i := 0; i < L; i++ {
			cur = cur*26 + uint64(A[i])
		}
		seen := map[uint64]bool{cur: true}
		for i := L; i < n; i++ {
			cur = cur*26 + uint64(A[i]) - uint64(A[i-L])*p
			if seen[cur] {
				return i - L + 1, true
			}
			seen[cur] = true
		}
		return 0, false
	}

	res, lo, hi := 0, 0, n
	for lo < hi {
		mi := (lo + hi + 1) / 2
		if pos, ok := test(mi); ok {
			lo = mi
			res = pos
		} else {
			hi = mi - 1
		}
	}
	return S[res : res+lo]
}
