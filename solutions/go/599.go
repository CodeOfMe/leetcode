// 599. Minimum Index Sum of Two Lists
package sol

// findRestaurant 找同时出现且索引和最小的餐厅
func findRestaurant(list1 []string, list2 []string) []string {
    // 建立 list2 索引
    idx2 := map[string]int{}
    for j, s := range list2 {
        idx2[s] = j
    }
    // 存储公共餐厅及其索引和
    dic := map[string]int{}
    for i, s := range list1 {
        if j, ok := idx2[s]; ok {
            dic[s] = i + j
        }
    }

    // 找到最小索引和
    minIndexSum := int(^uint(0) >> 1)
    for _, v := range dic {
        if v < minIndexSum {
            minIndexSum = v
        }
    }

    res := []string{}
    for k, v := range dic {
        if v == minIndexSum {
            res = append(res, k)
        }
    }
    return res
}
