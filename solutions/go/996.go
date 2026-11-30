// 996. Number of Squareful Arrays
package sol

import "math"

func numSquarefulPerms(A []int) int {
    // 用多重集合 cnt 记录各值的剩余个数；nex 记录可以构成平方和的相邻关系（按值去重）。
    isSquare := func(s int) bool {
        r := int(math.Sqrt(float64(s)) + 0.5)
        return r*r == s
    }

    cnt := map[int]int{}
    uniq := map[int]bool{}
    for _, a := range A {
        cnt[a]++
        uniq[a] = true
    }
    var uniqList []int
    for v := range uniq {
        uniqList = append(uniqList, v)
    }
    nex := map[int][]int{}
    for _, a := range uniqList {
        for _, b := range uniqList {
            if isSquare(a + b) {
                nex[a] = append(nex[a], b)
            }
        }
    }

    res := 0
    var dfs func(num int)
    dfs = func(num int) {
        if len(cnt) == 0 {
            res++
        }
        for _, nw := range nex[num] {
            if c, ok := cnt[nw]; ok && c > 0 {
                if cnt[nw]--; cnt[nw] == 0 {
                    delete(cnt, nw)
                }
                dfs(nw)
                cnt[nw]++
                _ = c
            }
        }
    }
    for _, a := range uniqList {
        if cnt[a]--; cnt[a] == 0 {
            delete(cnt, a)
        }
        dfs(a)
        cnt[a]++
    }
    return res
}
