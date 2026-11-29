// 954. Array of Doubled Pairs
package sol

import "sort"

func abs(x int) int {
    if x < 0 {
        return -x
    }
    return x
}

func canReorderDoubled(A []int) bool {
    cnt := map[int]int{}
    for _, x := range A {
        cnt[x]++
    }
    sorted := make([]int, len(A))
    copy(sorted, A)
    sort.SliceStable(sorted, func(i, j int) bool { return abs(sorted[i]) < abs(sorted[j]) })
    for _, a := range sorted {
        if cnt[a] > 0 && cnt[a*2] > 0 { // 与 2a 配对
            cnt[a]--
            cnt[a*2]--
        } else if cnt[a] > 0 && a%2 == 0 && cnt[a/2] > 0 { // 与 a/2 配对
            cnt[a]--
            cnt[a/2]--
        }
    }
    for _, a := range A {
        if cnt[a] != 0 {
            return false
        }
    }
    return true
}
