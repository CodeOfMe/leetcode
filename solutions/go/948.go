// 948. Bag of Tokens
package sol

import "sort"

func bagOfTokensScore(tokens []int, power int) int {
    sort.Ints(tokens)                 // 升序排序
    l, r, score := 0, len(tokens)-1, 0
    for l <= r {
        if power >= tokens[l] {       // 用最小令牌换分数
            power -= tokens[l]
            l++
            score++
        } else if score > 0 && l != r { // 用最大令牌换回得分
            power += tokens[r]
            r--
            score--
        } else {
            break
        }
    }
    return score
}
