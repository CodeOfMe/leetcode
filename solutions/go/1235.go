// 1235. Maximum Profit in Job Scheduling
package sol

import "sort"

func jobScheduling(startTime []int, endTime []int, profit []int) int {
    n := len(startTime)
    type job struct{ s, e, p int }
    jobs := make([]job, n)
    for i := 0; i < n; i++ {
        jobs[i] = job{startTime[i], endTime[i], profit[i]}
    }
    // 按结束时间排序
    sort.Slice(jobs, func(i, j int) bool { return jobs[i].e < jobs[j].e })
    // dp 对应 Python 里 dp=[[0,0]]，保存 (结束时间, 最大收益)
    dpE := []int{0}
    dpV := []int{0}
    for _, j := range jobs {
        // bisect(dp, [s+1]) - 1：最后一个 end <= s 的下标
        lo, hi := 0, len(dpE) // 第一个 end > s 的位置
        for lo < hi {
            mid := (lo + hi) / 2
            if dpE[mid] <= j.s {
                lo = mid + 1
            } else {
                hi = mid
            }
        }
        i := lo - 1
        if dpV[i]+j.p > dpV[len(dpV)-1] {
            dpE = append(dpE, j.e)
            dpV = append(dpV, dpV[i]+j.p)
        }
    }
    return dpV[len(dpV)-1]
}
