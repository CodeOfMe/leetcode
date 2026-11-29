// 978. Longest Turbulent Subarray
package sol

// 先用相邻比较得到趋势数组 arr（true 升序），再统计趋势交替的最长子数组
func maxTurbulenceSize(A []int) int {
    n := len(A)
    if n == 0 {
        return 0
    }
    // arr[i] 表示 A[i] < A[i+1]
    arr := make([]bool, n-1)
    for i := 1; i < n; i++ {
        arr[i-1] = A[i-1] < A[i]
    }

    // 长度不足 2 时结果是 n，否则初始为 2（与 Python 的 1 + (len>1) 对齐）
    cur, mx := 1, 1
    if n > 1 {
        cur, mx = 2, 2
    }
    for i := 1; i < n-1; i++ {
        // 相邻元素不等且趋势发生翻转，湍流长度 +1
        if A[i] != A[i+1] && arr[i] != arr[i-1] {
            cur++
            if cur > mx {
                mx = cur
            }
        } else {
            cur = 2
        }
    }
    return mx
}
