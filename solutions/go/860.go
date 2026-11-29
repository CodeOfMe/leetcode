// 860. Lemonade Change
package sol

// 贪心：统计 5 元和 10 元张数，对每位顾客尝试正确找零
func lemonadeChange(bills []int) bool {
    five, ten := 0, 0 // 5 元和 10 元的张数
    for _, num := range bills {
        if num == 5 {
            five++
        } else if num == 10 && five > 0 {
            ten++
            five--
        } else if num == 20 && five > 0 && ten > 0 {
            five-- // 20 元优先用 5+10 找零
            ten--
        } else if num == 20 && five >= 3 {
            five -= 3 // 否则用三张 5 元找零
        } else {
            return false // 无法找零
        }
    }
    return true
}
