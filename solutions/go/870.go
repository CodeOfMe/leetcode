// 870. Advantage Shuffle
package sol

import "sort"

// 贪心：A 降序视作“栈”（栈顶是最小值），按 B 升序逐个尝试用 A 的更大者压制
func advantageCount(A []int, B []int) []int {
    sort.Sort(sort.Reverse(sort.IntSlice(A))) // A 降序

    non := []int{}          // 未分配（废牌）
    res := make([]int, len(A))
    for i := range res {
        res[i] = -1 // 结果哨兵
    }

    // B 按 (值, 原下标) 升序处理
    type pair struct{ v, i int }
    pb := make([]pair, len(B))
    for i, v := range B {
        pb[i] = pair{v, i}
    }
    sort.Slice(pb, func(i, j int) bool { return pb[i].v < pb[j].v })

    for _, p := range pb {
        b := p.v
        // 把 A 中最小的、仍 <= b 的移到废牌
        for len(A) > 0 && A[len(A)-1] <= b {
            non = append(non, A[len(A)-1])
            A = A[:len(A)-1]
        }
        if len(A) > 0 {
            res[p.i] = A[len(A)-1] // 用剩余最小值压制
            A = A[:len(A)-1]
        } else {
            break // A 用尽
        }
    }
    // 把废牌填入尚未赋值的位置
    for i := range res {
        if res[i] == -1 {
            res[i] = non[len(non)-1]
            non = non[:len(non)-1]
        }
    }
    return res
}
