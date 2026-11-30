// 941. Valid Mountain Array
package sol

func validMountainArray(A []int) bool {
    n := len(A)
    if n == 0 { return false }
    mx, i := A[0], 0
    for k := 1; k < n; k++ {
        if A[k] > mx { mx = A[k]; i = k }
    }
    if !(0 < i && i < n-1) { return false }
    for k := 0; k < i; k++ {
        if !(A[k] < A[k+1]) { return false }
    }
    for k := i; k < n-1; k++ {
        if !(A[k] > A[k+1]) { return false }
    }
    return true
}
