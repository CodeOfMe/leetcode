// 990. Satisfiability of Equality Equations
package sol

func equationsPossible(equations []string) bool {
    parent := make([]byte, 26)
    for i := 0; i < 26; i++ {
        parent[i] = byte('a' + i)
    }
    var find func(c byte) byte
    find = func(c byte) byte {
        if parent[c-'a'] != c {
            parent[c-'a'] = find(parent[c-'a'])
        }
        return parent[c-'a']
    }
    // 先合并等号约束
    for _, eq := range equations {
        if eq[1] == '=' {
            rx := find(eq[0])
            ry := find(eq[len(eq)-1])
            parent[rx-'a'] = ry
        }
    }
    // 再检查非等号约束
    for _, eq := range equations {
        if eq[1] == '!' {
            if find(eq[0]) == find(eq[len(eq)-1]) {
                return false
            }
        }
    }
    return true
}
