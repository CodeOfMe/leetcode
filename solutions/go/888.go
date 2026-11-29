// 888. Fair Candy Swap
package sol

func fairCandySwap(A []int, B []int) []int {
	setA := map[int]bool{}
	sumA, sumB := 0, 0
	for _, v := range A {
		setA[v] = true
		sumA += v
	}
	for _, v := range B {
		sumB += v
	}
	diff := (sumA - sumB) / 2 // 双方糖果差值的一半
	for _, c := range B {
		if setA[c+diff] { // c+diff 在集合 A 中
			return []int{c + diff, c}
		}
	}
	return []int{}
}
