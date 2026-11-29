// 1013. Partition Array Into Three Parts With Equal Sum
package sol

// canThreePartsEqualSum 判断能否分成三等和子数组。Go 的 / 是截断除，
// 这里对负数对 Python 的 floor 整除做修正。
func canThreePartsEqualSum(A []int) bool {
    total := 0
    for _, a := range A {
        total += a
    }
    tar := total / 3
    if total%3 != 0 && total < 0 {
        tar--
    }
    sm, cnt := 0, 0
    for _, a := range A {
        sm += a
        if sm == tar {
            sm = 0
            cnt++
        }
    }
    return cnt == 3
}
