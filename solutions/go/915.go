// 915. Partition Array into Disjoint Intervals
package sol

func partitionDisjoint(A []int) int {
    // lMax 记录左端到 i 的最大值，rMin 记录 i 到右端的最小值
    n := len(A)
    lMax := make([]int, n)
    rMin := make([]int, n)
    mx := -1<<31
    mn := 1<<31 - 1
    for i, num := range A {
        if num > mx { mx = num }
        lMax[i] = mx
    }
    for i := n - 1; i >= 0; i-- {
        if A[i] < mn { mn = A[i] }
        rMin[i] = mn
    }
    for i := 0; i < n-1; i++ {
        if lMax[i] <= rMin[i+1] {
            return i + 1
        }
    }
    return n
}
