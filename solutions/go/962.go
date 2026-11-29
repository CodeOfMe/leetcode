// 962. Maximum Width Ramp
package sol

import "sort"

func maxWidthRamp(A []int) int {
    n := len(A)
    idx := make([]int, n)
    for i := range idx {
        idx[i] = i
    }
    // 稳定排序，值相等时按下标升序（贴近 Python）
    sort.SliceStable(idx, func(i, j int) bool { return A[idx[i]] < A[idx[j]] })
    // 忠实还原 Python：排序后逐元素处理，维护最小下标 ind 与答案 mx
    ind := 1<<31 - 1
    mx := 0
    i := 0
    for i < n {
        j := i
        lo, hi := idx[i], idx[i]
        for j+1 < n && A[idx[j+1]] == A[idx[i]] {
            j++
            if idx[j] < lo {
                lo = idx[j]
            }
            if idx[j] > hi {
                hi = idx[j]
            }
        }
        count := j - i + 1
        for t := 0; t < count; t++ {
            if ind != 1<<31-1 && hi-ind > mx {
                mx = hi - ind
            }
            if lo < ind {
                ind = lo
            }
        }
        i = j + 1
    }
    return mx
}
