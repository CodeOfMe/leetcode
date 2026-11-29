// 1154. Day of the Year
package sol

import "fmt"

func dayOfYear(date string) int {
    cnt := [12]int{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
    var y, m, d int
    fmt.Sscanf(date, "%d-%d-%d", &y, &m, &d)
    days := d
    for i := 0; i < m-1; i++ {
        days += cnt[i]
    }
    if m > 2 {
        if y%400 == 0 {
            days++
        } else if y%100 == 0 {
            // 非闰年
        } else if y%4 == 0 {
            days++
        }
    }
    return days
}
