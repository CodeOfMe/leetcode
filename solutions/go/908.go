// 908. Smallest Range I
package sol

func smallestRangeI(A []int, K int) int {
    mn, mx := A[0], A[0]
    for _, x := range A {
        if x < mn { mn = x }
        if x > mx { mx = x }
    }
    l, r := mn+K, mx-K
    if l >= r { return 0 }
    return r - l
}
