// 1014. Best Sightseeing Pair
package sol

// maxScoreSightseeingPair 维护 pre=max(A[i]+i)，逐步更新答案 mx=max(pre+A[j]-j)。
func maxScoreSightseeingPair(A []int) int {
    pre, mx := 0, -1<<31 // mx 对应 -inf
    for j, a := range A {
        if pre+a-j > mx {
            mx = pre + a - j
        }
        if a+j > pre {
            pre = a + j
        }
    }
    return mx
}
