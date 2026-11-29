// 1125. The Smallest Sufficient Team
package sol

func smallestSufficientTeam(reqSkills []string, people [][]string) []int {
    n := len(reqSkills)
    key := map[string]int{} // 技能 -> 索引
    for i, v := range reqSkills {
        key[v] = i
    }
    dp := map[int][]int{0: {}} // 技能集 -> 人员集合
    for i, p := range people {
        his := 0 // 当前人的技能状态
        for _, skill := range p {
            if k, ok := key[skill]; ok {
                his |= 1 << k
            }
        }
        // 快照当前 dp 的键，避免边遍历边修改
        cur := make([]int, 0, len(dp))
        for s := range dp {
            cur = append(cur, s)
        }
        for _, skillSet := range cur {
            need := dp[skillSet]
            withHim := skillSet | his
            if withHim == skillSet {
                continue
            }
            old, ok := dp[withHim]
            if !ok || len(old) > len(need)+1 {
                v := append(append([]int{}, need...), i)
                dp[withHim] = v
            }
        }
    }
    return dp[(1<<n)-1]
}
