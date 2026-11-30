// 972. Equal Rational Numbers
package sol

import "strconv"

func parseRational(s string) float64 {
    if i := stringsIndexByte(s, '('); i >= 0 {
        rep := s[i+1 : len(s)-1]
        expanded := s[:i]
        for r := 0; r < 20; r++ {
            expanded += rep
        }
        s = expanded
    }
    if len(s) > 20 {
        s = s[:20]
    }
    f, _ := strconv.ParseFloat(s, 64)
    return f
}

func stringsIndexByte(s string, b byte) int {
    for i := 0; i < len(s); i++ {
        if s[i] == b {
            return i
        }
    }
    return -1
}

func isRationalEqual(s string, t string) bool {
    return parseRational(s) == parseRational(t)
}
