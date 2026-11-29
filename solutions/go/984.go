// 984. String Without AAA or BBB
package sol

import "strings"

func strWithout3a3b(A int, B int) string {
    var sb strings.Builder
    for A > 0 || B > 0 {
        if A >= B {
            a := 1
            if A >= 2 {
                a = 2
            }
            b := 0
            if A-a-B < 1 && B >= 2 {
                b = 2
            } else if B > 0 {
                b = 1
            }
            sb.WriteString(strings.Repeat("a", a))
            sb.WriteString(strings.Repeat("b", b))
            A -= a
            B -= b
        } else {
            b := 1
            if B >= 2 {
                b = 2
            }
            a := 0
            if B-b-A < 1 && A >= 2 {
                a = 2
            } else if A > 0 {
                a = 1
            }
            sb.WriteString(strings.Repeat("b", b))
            sb.WriteString(strings.Repeat("a", a))
            A -= a
            B -= b
        }
    }
    return sb.String()
}
