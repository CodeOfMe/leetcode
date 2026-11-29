// 838. Push Dominoes
package sol

func pushDominoes(dominoes string) string {
    n := len(dominoes)
    // l[i]: 到右侧最近 L 的距离（中间无 R）；r[i]: 到左侧最近 R 的距离
    l := make([]int, n)
    r := make([]int, n)
    for i := 0; i < n; i++ {
        l[i] = -1
        r[i] = -1
    }
    preR := -1
    for i := 0; i < n; i++ {
        if dominoes[i] == '.' && preR != -1 {
            r[i] = i - preR
        } else if dominoes[i] == 'R' {
            preR = i
        } else if dominoes[i] == 'L' {
            preR = -1
        }
    }
    preL := -1
    for i := n - 1; i >= 0; i-- {
        if dominoes[i] == '.' && preL != -1 {
            l[i] = preL - i
        } else if dominoes[i] == 'L' {
            preL = i
        } else if dominoes[i] == 'R' {
            preL = -1
        }
    }
    res := []byte{}
    for i := 0; i < n; i++ {
        if dominoes[i] == 'L' || dominoes[i] == 'R' {
            res = append(res, dominoes[i])
        } else if l[i] != -1 && r[i] != -1 {
            if l[i] < r[i] {
                res = append(res, 'L')
            } else if r[i] < l[i] {
                res = append(res, 'R')
            } else {
                res = append(res, '.')
            }
        } else if l[i] != -1 {
            res = append(res, 'L')
        } else if r[i] != -1 {
            res = append(res, 'R')
        } else {
            res = append(res, '.')
        }
    }
    return string(res)
}
