// 9. Palindrome Number
package sol

import "strconv"

// 判断整数是否为回文数：转成字符串与反转比较
func isPalindrome(x int) bool {
    s := strconv.Itoa(x)
    for i, j := 0, len(s)-1; i < j; i, j = i+1, j-1 {
        if s[i] != s[j] {
            return false
        }
    }
    return true
}
