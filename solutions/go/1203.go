// 1203. Sort Items by Groups Respecting Dependencies
package sol

// Kahn 拓扑排序；返回排序结果，若成环返回空
func topoSort(points []int, pre map[int]map[int]bool, suc map[int][]int) []int {
    order := []int{}
    sources := []int{}
    for _, p := range points {
        if len(pre[p]) == 0 {
            sources = append(sources, p)
        }
    }
    for len(sources) > 0 {
        s := sources[len(sources)-1]
        sources = sources[:len(sources)-1]
        order = append(order, s)
        for _, u := range suc[s] {
            delete(pre[u], s)
            if len(pre[u]) == 0 {
                sources = append(sources, u)
            }
        }
    }
    if len(order) != len(points) {
        return []int{}
    }
    return order
}

func sortItems(n int, m int, group []int, beforeItems [][]int) []int {
    // 给未分组物品分配新组号
    for i := 0; i < n; i++ {
        if group[i] == -1 {
            group[i] = m
            m++
        }
    }

    group2item := map[int][]int{}
    for i := 0; i < n; i++ {
        group2item[group[i]] = append(group2item[group[i]], i)
    }

    // 组间图 g_pre/g_suc，组内物品图 t_pre/t_suc
    gPre := map[int]map[int]bool{}
    gSuc := map[int][]int{}
    tPre := map[int]map[int]bool{}
    tSuc := map[int][]int{}
    ensure := func(mp map[int]map[int]bool, k int) {
        if mp[k] == nil {
            mp[k] = map[int]bool{}
        }
    }
    for i := 0; i < n; i++ {
        ensure(gPre, group[i])
        ensure(tPre, i)
    }
    for i := 0; i < n; i++ {
        for _, j := range beforeItems[i] {
            if group[i] == group[j] {
                ensure(tPre, i)
                tPre[i][j] = true
                tSuc[j] = append(tSuc[j], i)
            } else {
                ensure(gPre, group[i])
                gPre[group[i]][group[j]] = true
                gSuc[group[j]] = append(gSuc[group[j]], group[i])
            }
        }
    }

    // 先对组拓扑排序
    allGroups := []int{}
    for g := range group2item {
        allGroups = append(allGroups, g)
    }
    groupsOrder := topoSort(allGroups, gPre, gSuc)
    if len(groupsOrder) != len(allGroups) {
        return []int{}
    }

    // 再对每个组内物品拓扑排序
    tOrder := []int{}
    for _, g := range groupsOrder {
        items := group2item[g]
        iOrder := topoSort(items, tPre, tSuc)
        if len(iOrder) != len(items) {
            return []int{}
        }
        tOrder = append(tOrder, iOrder...)
    }
    if len(tOrder) != n {
        return []int{}
    }
    return tOrder
}
