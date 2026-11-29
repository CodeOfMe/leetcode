// 985. Sum of Even Numbers After Queries
package sol

func sumEvenAfterQueries(A []int, queries [][]int) []int {
    evenSum := 0
    for _, a := range A {
        if a%2 == 0 {
            evenSum += a
        }
    }
    res := make([]int, 0, len(queries))
    for _, q := range queries {
        val, ind := q[0], q[1]
        if A[ind]%2 == 0 {
            evenSum -= A[ind]
        }
        A[ind] += val
        if A[ind]%2 == 0 {
            evenSum += A[ind]
        }
        res = append(res, evenSum)
    }
    return res
}
