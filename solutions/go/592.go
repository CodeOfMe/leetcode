// 592. Fraction Addition
package sol

import (
    "fmt"
    "strconv"
)

func gcd592(a, b int) int {
    if a < 0 {
        a = -a
    }
    if b < 0 {
        b = -b
    }
    for b != 0 {
        a, b = b, a%b
    }
    return a
}

func lcm592(x, y int) int {
    if x == 0 || y == 0 {
        return 0
    }
    v := x / gcd592(x, y)
    if v < 0 {
        v = -v
    }
    return v * y
}

// calc 解析字符串中的一个分数片段
func calc592(e string, i int) (int, int) {
    n := len(e)
    l, r := i-1, i+1
    for l > 0 && e[l-1] >= '0' && e[l-1] <= '9' {
        l -= 1
    }
    for r < n-1 && e[r+1] >= '0' && e[r+1] <= '9' {
        r += 1
    }
    num, _ := strconv.Atoi(e[l:i])
    if l > 0 && e[l-1] == '-' {
        num = -num
    }
    den, _ := strconv.Atoi(e[i+1 : r+1])
    return num, den
}

func fractionAddition(expression string) string {
    num, den := 0, 1
    started := false
    for i := 0; i < len(expression); i++ {
        if expression[i] == '/' {
            l2, d2 := calc592(expression, i)
            if !started {
                num, den = l2, d2
                started = true
            } else {
                newD := lcm592(den, d2)
                newN := num*(newD/den) + l2*(newD/d2)
                if newN != 0 {
                    g := gcd592(newD, newN)
                    num = newN / g
                    den = newD / g
                } else {
                    num, den = 0, 1
                }
            }
        }
    }
    return fmt.Sprintf("%d/%d", num, den)
}
