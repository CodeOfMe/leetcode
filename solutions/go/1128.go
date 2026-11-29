// 1128. Number of Equivalent Domino Pairs
package sol

func numEquivDominoPairs(dominoes [][]int) int {
    count := map[int]int{} // 排序后的骨牌 -> 出现次数
    for _, d := range dominoes {
        a, b := d[0], d[1]
        if a > b {
            a, b = b, a // sorted
        }
        count[a*10+b]++
    }
    res := 0
    for _, v := range count {
        res += v * (v - 1) / 2 // 组合数 C(v,2)
    }
    return res
}
