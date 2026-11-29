// 831. Masking Personal Information
package sol

import (
    "strings"
)

func maskPII(s string) string {
    // 邮箱：含 '@'
    if at := strings.IndexByte(s, '@'); at >= 0 {
        low := strings.ToLower(s)
        at = strings.IndexByte(low, '@')
        name := low[:at]
        return name[0:1] + "*****" + name[len(name)-1:] + "@" + low[at+1:]
    }
    // 电话：仅提取数字
    digits := strings.Builder{}
    for _, c := range s {
        if c >= '0' && c <= '9' {
            digits.WriteRune(c)
        }
    }
    d := digits.String()
    dn := len(d)
    last4 := d[dn-4:]
    if dn > 10 {
        return "+" + strings.Repeat("*", dn-10) + "-***-***-" + last4
    }
    return "***-***-" + last4
}
