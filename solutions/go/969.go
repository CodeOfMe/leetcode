// 969. Pancake Sorting
package sol

func pancakeSort(A []int) []int {
    res := []int{}
    n := len(A)
    for x := n; x > 1; x-- {
        i := 0
        for A[i] != x {
            i++
        }
        res = append(res, i+1, x)
        tmp := []int{}
        for k := n - 1; k > i; k-- { // A[:i:-1]
            tmp = append(tmp, A[k])
        }
        for k := 0; k < i; k++ { // A[:i]
            tmp = append(tmp, A[k])
        }
        A = tmp
        n = len(A)
    }
    return res
}
