// 779. K-th Symbol in Grammar
package sol

func kthGrammar(n int, k int) int {
	// 求第 N 行第 K 列格子的值。
	// N 大于 1 时，递归取上一层对应位置的值，再按 K 的奇偶做异或。
	if n > 1 {
		return kthGrammar(n-1, (k+1)/2) ^ ((k - 1) % 2)
	}
	return 0
}
