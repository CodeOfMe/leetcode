// 822. Card Flipping Game
package sol

func flipGame(fronts []int, backs []int) int {
    // 同一张牌正反面相同的数字一定被选中，需排除。
    same := map[int]bool{}
    for i := range fronts {
        if fronts[i] == backs[i] {
            same[fronts[i]] = true
        }
    }
    // 在候选（出现在任意面且不在 same 中的数字）里取最小值。
    best := 1001
    for i := range fronts {
        if !same[fronts[i]] && fronts[i] < best {
            best = fronts[i]
        }
        if !same[backs[i]] && backs[i] < best {
            best = backs[i]
        }
    }
    if best == 1001 {
        return 0
    }
    return best
}
