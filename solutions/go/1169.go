// 1169. Invalid Transactions
package sol

import (
    "sort"
    "strconv"
    "strings"
)

// 非法：金额 > 1000，或与同名其它交易时间差 <=60 且城市不同。
// 仿 Python：按时间排序处理，维护每个 name 的历史索引列表，倒序回看近 60 分钟。
func invalidTransactions(transactions []string) []string {
    type T struct{ name, time, amount, city string }
    ts := make([]T, len(transactions))
    for i, t := range transactions {
        p := strings.Split(t, ",")
        ts[i] = T{p[0], p[1], p[2], p[3]}
    }
    order := make([]int, len(ts))
    for i := range order {
        order[i] = i
    }
    sort.SliceStable(order, func(a, b int) bool {
        ta, _ := strconv.Atoi(ts[order[a]].time)
        tb, _ := strconv.Atoi(ts[order[b]].time)
        return ta < tb
    })
    ret := map[string]bool{}
    last := map[string][]int{} // name -> 已处理交易索引
    for _, idx := range order {
        cur := ts[idx]
        amt, _ := strconv.Atoi(cur.amount)
        tm, _ := strconv.Atoi(cur.time)
        if amt > 1000 {
            ret[cur.name+","+cur.time+","+cur.amount+","+cur.city] = true
        }
        if v, ok := last[cur.name]; ok {
            for t := len(v) - 1; t >= 0; t-- {
                o := ts[v[t]]
                ot, _ := strconv.Atoi(o.time)
                if tm-ot > 60 {
                    break
                }
                if cur.city != o.city {
                    ret[cur.name+","+o.time+","+o.amount+","+o.city] = true
                    ret[cur.name+","+cur.time+","+cur.amount+","+cur.city] = true
                }
            }
            last[cur.name] = append(v, idx)
        } else {
            last[cur.name] = []int{idx}
        }
    }
    res := []string{}
    for s := range ret {
        res = append(res, s)
    }
    return res
}
