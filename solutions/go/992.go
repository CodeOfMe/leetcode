// 992. Subarrays with K Different Integers
package sol

func subarraysWithKDistinct(A []int, K int) int {
    // 恰好 K 种 = 最多 K 种 - 最多 K-1 种
    return atMostK992(A, K) - atMostK992(A, K-1)
}

// 统计最多 K 种不同整数的子数组数
func atMostK992(A []int, K int) int {
    count := map[int]int{}
    res, i := 0, 0
    for j := range A {
        if count[A[j]] == 0 {
            K--
        }
        count[A[j]]++
        for K < 0 {
            count[A[i]]--
            if count[A[i]] == 0 {
                K++
            }
            i++
        }
        res += j - i + 1
    }
    return res
}
