// 978. Longest Turbulent Subarray
package sol

func maxTurbulenceSize(A []int) int {
    n := len(A)
    if n == 0 {
        return 0
    }
    // 记录每对相邻元素是否成升序
    arr := make([]bool, 0, n)
    for i := 1; i < n; i++ {
        arr = append(arr, A[i-1] < A[i])
    }
    cur := 1
    if n > 1 {
        cur = 2
    }
    mx := cur
    for i := 1; i < len(arr); i++ {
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
