// 13. Roman to Integer
package sol

func romanValue(c byte) int {
    switch c {
    case 'M':
        return 1000
    case 'D':
        return 500
    case 'C':
        return 100
    case 'L':
        return 50
    case 'X':
        return 10
    case 'V':
        return 5
    default:
        return 1
    }
}

// 反向遍历：当前值小于后一位则减，否则加（初始后一位视为 'I'）
func romanToInt(s string) int {
    sm := 0
    pre := romanValue('I')
    for i := len(s) - 1; i >= 0; i-- {
        v := romanValue(s[i])
        if v < pre {
            sm -= v
        } else {
            sm += v
        }
        pre = v
    }
    return sm
}
