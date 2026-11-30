// 942. DI String Match
package sol

func diStringMatch(S string) []int {
    l, r := 0, len(S)
    arr := make([]int, 0, len(S)+1)
    for _, s := range S {
        if s == 'I' {
            arr = append(arr, l)
            l++
        } else {
            arr = append(arr, r)
            r--
        }
    }
    arr = append(arr, l)
    return arr
}
