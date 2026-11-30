// 904. Fruit Into Baskets
package sol

// 滑动窗口：last 记录每种水果最后出现的位置。
// 当已记录 2 种水果且当前水果是新种类时，丢弃最后出现最早的那种，
// 左指针 i 移到该位置之后。res 取窗口最大长度。
func totalFruit(tree []int) int {
    res, i := 0, 0
    last := map[int]int{}
    for j, val := range tree {
        // 当前已记录 2 种且当前水果未出现过：丢弃最后出现最早的那种
        if len(last) == 2 {
            if _, ok := last[val]; !ok {
                pre := -1
                for _, p := range last {
                    if pre == -1 || p < pre {
                        pre = p
                    }
                }
                i = pre + 1
                delete(last, tree[pre])
            }
        }
        last[val] = j
        if j-i+1 > res {
            res = j - i + 1
        }
    }
    return res
}
