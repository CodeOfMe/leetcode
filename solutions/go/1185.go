// 1185. Day of the Week
package sol

func dayOfTheWeek(day int, month int, year int) string {
    names := []string{"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"}
    t := []int{0, 3, 2, 5, 0, 3, 5, 6, 1, 4, 6, 4}
    y := year
    if month < 3 {
        y -= 1
    }
    w := (y + y/4 - y/100 + y/400 + t[month-1] + day) % 7
    return names[w]
}
