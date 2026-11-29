// 950. Reveal Cards In Increasing Order
package sol

import "sort"

func deckRevealedIncreasing(deck []int) []int {
    sort.Ints(deck)                   // 升序的牌
    n := len(deck)
    q := make([]int, 0, 2*n+2)        // 指示器队列
    for i := 0; i < n; i++ {
        q = append(q, i)
    }
    head := 0
    ans := make([]int, n)
    for i := 0; i < n; i++ {
        ans[q[head]] = deck[i]        // 最小的牌放到队首位置
        head++
        if len(q)-head > 0 {          // 队首移到队尾
            q = append(q, q[head])
            head++
        }
    }
    return ans
}
