// 1209. Remove All Adjacent Duplicates in String II
package sol

type item struct {
    c   byte
    cnt int
}

// 栈记录 (字符, 连续次数)；达到 k 次则弹出
func removeDuplicates(s string, k int) string {
    stack := []item{}
    for i := 0; i < len(s); i++ {
        c := s[i]
        if len(stack) == 0 || stack[len(stack)-1].c != c {
            stack = append(stack, item{c, 1})
        } else {
            stack[len(stack)-1].cnt++
        }
        if len(stack) > 0 && stack[len(stack)-1].cnt == k {
            stack = stack[:len(stack)-1] // 达到 k 次，弹出
        }
    }
    var sb []byte
    for _, it := range stack {
        for j := 0; j < it.cnt; j++ {
            sb = append(sb, it.c)
        }
    }
    return string(sb)
}
