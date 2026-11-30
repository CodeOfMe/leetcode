// 946. Validate Stack Sequences
package sol

// 用辅助数组 arr 模拟栈，i 跟踪 popped 当前待匹配元素。
// 每次压入后，若栈顶等于 popped[i] 就出栈并 i++。
// 最后检查 arr 剩余元素能否逆序匹配 popped 的剩余部分。
func validateStackSequences(pushed []int, popped []int) bool {
    arr := []int{}
    i := 0
    for _, num := range pushed {
        arr = append(arr, num)
        for len(arr) > 0 && arr[len(arr)-1] == popped[i] {
            i++
            arr = arr[:len(arr)-1]
        }
    }
    // 检查 arr 剩余元素是否逆序匹配 popped[i:]
    rem := popped[i:]
    if len(arr) != len(rem) {
        return false
    }
    for k := 0; k < len(arr); k++ {
        if arr[k] != rem[len(rem)-1-k] {
            return false
        }
    }
    return true
}
