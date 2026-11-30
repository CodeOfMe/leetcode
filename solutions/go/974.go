// 974. Subarray Sums Divisible by K
package sol

func subarraysDivByK(A []int, K int) int {
    // 前缀和取模计数，注意把负余数调整成非负以对齐 Python。
    cnt := make([]int, K)
    res, sm := 0, 0
    cnt[0] = 1
    for _, a := range A {
        sm = ((sm+a)%K + K) % K
        cnt[sm]++
        res += cnt[sm] - 1
    }
    return res
}
