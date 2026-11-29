// 757. Set Intersection Size At Least Two
package sol

import "sort"

// 按区间结束位置升序排序，贪心维护已选整数集合 solution（升序）。
// 对每个区间：若已选数不够两个落在区间内，就补选区间末尾的 end-1、end。
func intersectionSizeTwo(intervals [][]int) int {
    sort.Slice(intervals, func(i, j int) bool {
        if intervals[i][1] != intervals[j][1] {
            return intervals[i][1] < intervals[j][1]
        }
        return intervals[i][0] < intervals[j][0]
    })

    var solution []int
    for _, iv := range intervals {
        start, end := iv[0], iv[1]
        if len(solution) == 0 || solution[len(solution)-1] < start {
            // 区间内一个已选数都没有：补两个
            solution = append(solution, end-1)
            solution = append(solution, end)
        } else if solution[len(solution)-2] < start {
            // 只有一个已选数落在区间内：再补一个
            solution = append(solution, end)
        }
    }
    return len(solution)
}
