// 873. Length of Longest Fibonacci Subsequence
package sol

func lenLongestFibSubseq(A []int) int {
	n := len(A)
	pair := map[[2]int]int{} // (a,b) -> 长度
	back := map[int]bool{}   // 已遍历过的元素
	res := 0
	for i := 0; i < n; i++ {
		back[A[i]] = true
		j := i + 1
		mx := 2 * A[i]
		for j < n && A[j] < mx {
			var v int
			if prev, ok := pair[[2]int{A[j] - A[i], A[i]}]; ok {
				v = prev + 1 // 前一对存在，长度加 1
			} else if back[A[j]-A[i]] {
				v = 3
			} else {
				v = 2
			}
			pair[[2]int{A[i], A[j]}] = v
			if v > res {
				res = v
			}
			j++
		}
	}
	if res > 2 {
		return res
	}
	return 0
}
