// 1131. Maximum Absolute Sum of Any Expression
package sol

func maxAbsValExpr(arr1 []int, arr2 []int) int {
    l1, l2, l3, l4 := []int{}, []int{}, []int{}, []int{} // 四种线性组合
    for i := 0; i < len(arr1); i++ {
        l1 = append(l1, arr1[i]+arr2[i]+i)
        l2 = append(l2, arr1[i]-arr2[i]+i)
        l3 = append(l3, -arr1[i]+arr2[i]+i)
        l4 = append(l4, -arr1[i]-arr2[i]+i)
    }
    span := func(l []int) int {
        mn, mx := l[0], l[0]
        for _, v := range l {
            if v < mn {
                mn = v
            }
            if v > mx {
                mx = v
            }
        }
        return mx - mn
    }
    res := []int{span(l1), span(l2), span(l3), span(l4)}
    best := res[0]
    for _, v := range res {
        if v > best {
            best = v
        }
    }
    return best
}
