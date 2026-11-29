// 896. Monotonic Array
package sol

func isMonotonic(A []int) bool {
	nonDecreasing, nonIncreasing := true, true
	for i := 1; i < len(A); i++ {
		if A[i] < A[i-1] {
			nonDecreasing = false // 破坏非递减
		}
		if A[i] > A[i-1] {
			nonIncreasing = false // 破坏非递增
		}
	}
	return nonDecreasing || nonIncreasing
}
