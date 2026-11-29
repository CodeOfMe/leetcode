// 491. Non-decreasing Subsequences
package sol

import "strconv"

// 用 map 以“序列化后的字符串”为键去重，忠实还原 Python 集合的增量构造：
// 每来一个 num，把集合中“空或末尾<=num”的序列追加 num 后并回集合。
func serialize(a []int) string {
    s := ""
    for _, v := range a {
        s += strconv.Itoa(v+100) + ","
    }
    return s
}

func findSubsequences(nums []int) [][]int {
    subs := map[string][]int{}
    subs[""] = []int{}
    for _, num := range nums {
        add := [][]int{}
        for _, sub := range subs {
            if len(sub) == 0 || sub[len(sub)-1] <= num {
                t := append(append([]int{}, sub...), num)
                add = append(add, t)
            }
        }
        for _, t := range add {
            subs[serialize(t)] = t
        }
    }
    res := [][]int{}
    for _, sub := range subs {
        if len(sub) >= 2 {
            res = append(res, sub)
        }
    }
    return res
}
