// 839. Similar String Groups
package sol

func numSimilarGroups(a []string) int {
    // 去重，得到唯一节点集合
    setMap := map[string]bool{}
    for _, s := range a {
        setMap[s] = true
    }
    uniq := []string{}
    for s := range setMap {
        uniq = append(uniq, s)
    }
    n := len(uniq)
    L := len(a[0])
    edges := map[string][]string{}
    for _, s := range uniq {
        edges[s] = []string{}
    }
    if len(a) >= 2*L {
        // 分支一：枚举交换两个字符的变体
        for _, s := range uniq {
            for i := 0; i < L-1; i++ {
                for j := i + 1; j < L; j++ {
                    t := []byte(s)
                    t[i], t[j] = t[j], t[i]
                    ts := string(t)
                    if setMap[ts] {
                        edges[s] = append(edges[s], ts)
                        edges[ts] = append(edges[ts], s)
                    }
                }
            }
        }
    } else {
        // 分支二：两两比较，相同字符数 == len-2 视为相似
        for p := 0; p < n; p++ {
            for q := p + 1; q < n; q++ {
                same := 0
                for i := 0; i < L; i++ {
                    if uniq[p][i] == uniq[q][i] {
                        same++
                    }
                }
                if same == L-2 {
                    edges[uniq[p]] = append(edges[uniq[p]], uniq[q])
                    edges[uniq[q]] = append(edges[uniq[q]], uniq[p])
                }
            }
        }
    }
    visited := map[string]bool{}
    res := 0
    for _, s := range uniq {
        if visited[s] {
            continue
        }
        res++
        stack := []string{s}
        visited[s] = true
        for len(stack) > 0 {
            cur := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            for _, v := range edges[cur] {
                if !visited[v] {
                    visited[v] = true
                    stack = append(stack, v)
                }
            }
        }
    }
    return res
}
