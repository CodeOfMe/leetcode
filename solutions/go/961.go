// 961. N-Repeated Element in Size 2N Array
package sol

func repeatedNTimes(A []int) int {
    // 题目保证仅一个元素重复，返回第一个重复出现的即可
    for i := 0; i < len(A); i++ {
        for j := i + 1; j < len(A); j++ {
            if A[i] == A[j] {
                return A[i]
            }
        }
    }
    return A[0]
}
