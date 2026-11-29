// 813. Largest Sum of Averages
package sol

// 记忆化搜索：search(n, k) 表示把前 n 个数分成 k 组的最大平均分之和
func largestSumOfAverages(A []int, K int) float64 {
    n := len(A)
    memo := make([][]float64, n+1)
    seen := make([][]bool, n+1)
    for i := range memo {
        memo[i] = make([]float64, K+1)
        seen[i] = make([]bool, K+1)
    }
    var search func(i, k int) float64
    search = func(i, k int) float64 {
        if i < k {
            return 0.0
        }
        if seen[i][k] {
            return memo[i][k]
        }
        seen[i][k] = true
        if k == 1 {
            s := 0.0
            for j := 0; j < i; j++ {
                s += float64(A[j])
            }
            memo[i][k] = s / float64(i)
            return memo[i][k]
        }
        cur, best := 0.0, 0.0
        for p := i - 1; p >= 1; p-- {
            cur += float64(A[p])
            cand := search(p, k-1) + cur/float64(i-p)
            if cand > best {
                best = cand
            }
        }
        memo[i][k] = best
        return best
    }
    return search(n, K)
}
