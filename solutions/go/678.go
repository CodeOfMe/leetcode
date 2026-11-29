// 678. Valid Parenthesis String
package sol

// 两个切片分别记录左括号与星号的下标，最后用星号匹配剩余左括号
func checkValidString(s string) bool {
    var left, star []int
    for i := 0; i < len(s); i++ {
        switch s[i] {
        case '(':
            left = append(left, i)
        case '*':
            star = append(star, i)
        default: // ')'
            if len(left) > 0 {
                left = left[:len(left)-1]
            } else if len(star) > 0 {
                star = star[:len(star)-1]
            } else {
                return false
            }
        }
    }
    // 星号需在左括号之后才能填补
    for len(left) > 0 && len(star) > 0 && left[len(left)-1] < star[len(star)-1] {
        left = left[:len(left)-1]
        star = star[:len(star)-1]
    }
    return len(left) == 0
}
