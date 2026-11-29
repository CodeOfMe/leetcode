// 1186. Maximum Subarray Sum with One Deletion
package sol

// 用前缀/后缀最大子数组和（Kadane 变体），枚举被删除的位置
func maximumSum(arr []int) int {
    n := len(arr)
    lSum := make([]int, n) // 以 i 结尾的最大子数组和
    rSum := make([]int, n) // 以 i 开头的最大子数组和

    // 正向累积：sm - mn 即以 i 结尾的最大子数组和
    sm, mn := 0, 0
    for i := 0; i < n; i++ {
        sm += arr[i]
        lSum[i] = sm - mn
        if sm < mn {
            mn = sm
        }
    }
    // 逆向累积：以 i 开头的最大子数组和
    sm, mn = 0, 0
    for i := n - 1; i >= 0; i-- {
        sm += arr[i]
        rSum[i] = sm - mn
        if sm < mn {
            mn = sm
        }
    }

    res, mx := -1<<31, -1<<31
    hasNonNeg := false
    for i := 0; i < n; i++ {
        cur := lSum[i] + rSum[i] - arr[i] // 不删除，包含 i
        if arr[i] < 0 {
            cur = lSum[i] + rSum[i] - 2*arr[i] // 删除 i
        }
        if cur > res {
            res = cur
        }
        if arr[i] >= 0 {
            hasNonNeg = true
        }
        if arr[i] > mx {
            mx = arr[i]
        }
    }
    // 有非负数则返回带删除的最大和，否则只能保留单个最大值
    if hasNonNeg {
        return res
    }
    return mx
}
