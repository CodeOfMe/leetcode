// 826. Most Profit Assigning Work
package sol

import "sort"

// 把 (difficulty, profit) 按难度排序，工人能力升序，双指针维护当前可得最大利润。
func maxProfitAssignment826(difficulty []int, profit []int, worker []int) int {
    n := len(difficulty)
    type job struct{ d, p int }
    jobs := make([]job, n)
    for i := 0; i < n; i++ {
        jobs[i] = job{difficulty[i], profit[i]}
    }
    sort.Slice(jobs, func(i, j int) bool { return jobs[i].d < jobs[j].d })
    sort.Ints(worker)

    res, i, maxp := 0, 0, 0
    for _, ability := range worker {
        for i < n && ability >= jobs[i].d {
            if jobs[i].p > maxp {
                maxp = jobs[i].p
            }
            i++
        }
        res += maxp
    }
    return res
}
