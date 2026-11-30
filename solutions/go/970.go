// 970. Powerful Integers
package sol

import "sort"

func powerfulIntegers(x int, y int, bound int) []int {
    seen := map[int]bool{}
    for px := 1; px <= bound; px *= x {
        for py := 1; px+py <= bound; py *= y {
            seen[px+py] = true
            if y == 1 {
                break
            }
        }
        if x == 1 {
            break
        }
    }
    res := []int{}
    for v := range seen {
        res = append(res, v)
    }
    sort.Ints(res)
    return res
}
