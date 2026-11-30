// 636. Exclusive Time of Functions
package sol

import "strconv"
import "strings"

// 用栈维护正在运行的任务，记录开始时间与已累计子任务时间。
func exclusiveTime(n int, logs []string) []int {
    res := make([]int, n)
    type frame struct{ startTime, prevExec int }
    stack := []frame{}
    for _, log := range logs {
        info := strings.Split(log, ":")
        id, _ := strconv.Atoi(info[0])
        time, _ := strconv.Atoi(info[2])
        if info[1] == "start" {
            stack = append(stack, frame{time, 0})
        } else {
            top := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            duration := time - top.startTime + 1
            res[id] += duration - top.prevExec
            if len(stack) > 0 {
                stack[len(stack)-1].prevExec += duration
            }
        }
    }
    return res
}
