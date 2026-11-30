// 997. Find the Town Judge
package sol

func findJudge(N int, trust [][]int) int {
    // 法官：出度 0 且入度 N-1。用度统计等价 Python Counter(most_common)。
    indeg := make([]int, N+1)
    outdeg := make([]int, N+1)
    for _, t := range trust {
        outdeg[t[0]]++
        indeg[t[1]]++
    }
    for j := 1; j <= N; j++ {
        if outdeg[j] == 0 && indeg[j] == N-1 {
            return j
        }
    }
    return -1
}
