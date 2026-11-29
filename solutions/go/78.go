// 78. Subsets
package sol

func subsets(nums []int) [][]int {
    res := [][]int{{}}
    for _, num := range nums {
        sz := len(res)
        for i := 0; i < sz; i++ {
            t := make([]int, len(res[i]))
            copy(t, res[i])
            t = append(t, num)
            res = append(res, t)
        }
    }
    return res
}
