// 682. Baseball Game
package sol

import "strconv"

// 栈 arr 处理数字与 C/D/+ 操作，最后求和
func calPoints(ops []string) int {
    var arr []int
    for _, op := range ops {
        c0 := op[0]
        if c0 >= '0' && c0 <= '9' {
            v, _ := strconv.Atoi(op)
            arr = append(arr, v)
        } else if c0 == '-' && len(op) > 1 {
            v, _ := strconv.Atoi(op)
            arr = append(arr, v)
        } else if c0 == 'C' && len(arr) > 0 {
            arr = arr[:len(arr)-1]
        } else if c0 == 'D' && len(arr) > 0 {
            arr = append(arr, arr[len(arr)-1]*2)
        } else if len(arr) >= 2 {
            arr = append(arr, arr[len(arr)-1]+arr[len(arr)-2])
        }
    }
    total := 0
    for _, v := range arr {
        total += v
    }
    return total
}
