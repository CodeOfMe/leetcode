// 1096. Brace Expansion II
package sol

import (
    "sort"
    "unicode"
)

// braceExpansionII 用栈解析花括号表达式，集合按笛卡尔积/并集展开。
func braceExpansionII(expression string) []string {
    var stack [][]string
    var res, cur []string

    // orEmpty 模拟 Python 的 `cur or ['']`：空集合视为含一个空串。
    orEmpty := func(s []string) []string {
        if len(s) == 0 {
            return []string{""}
        }
        return s
    }

    for _, v := range expression {
        switch {
        case unicode.IsLetter(v):
            // 字母：把该字符接到当前每个子集后面
            base := orEmpty(cur)
            next := make([]string, 0, len(base))
            for _, c := range base {
                next = append(next, string(c)+string(v))
            }
            cur = next
        case v == '{':
            // 左括号：把外层 res、cur 压栈，开启新作用域
            stack = append(stack, res)
            stack = append(stack, cur)
            res, cur = nil, nil
        case v == '}':
            // 右括号：弹出外层集合，做笛卡尔积后并入外层结果
            pre := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            preRes := stack[len(stack)-1]
            stack = stack[:len(stack)-1]

            combined := append(append([]string{}, res...), cur...)
            base := orEmpty(pre)
            var next []string
            for _, c := range combined {
                for _, p := range base {
                    next = append(next, p+c)
                }
            }
            cur = next
            res = preRes
        case v == ',':
            // 逗号：当前集合并入结果集，清空当前集合
            res = append(res, cur...)
            cur = nil
        }
    }

    // res + cur 去重后排序
    set := map[string]bool{}
    for _, s := range append(append([]string{}, res...), cur...) {
        set[s] = true
    }
    out := make([]string, 0, len(set))
    for s := range set {
        out = append(out, s)
    }
    sort.Strings(out)
    return out
}
