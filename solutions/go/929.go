// 929. Unique Email Addresses
package sol

import "strings"

// 用集合存去重后的有效邮箱数量
func numUniqueEmails(emails []string) int {
	rec := map[string]bool{}
	for _, email := range emails {
		parts := strings.SplitN(email, "@", 2)
		local, domain := parts[0], parts[1]
		// 移除 '+' 及之后内容，并去掉 '.'
		local = strings.SplitN(local, "+", 2)[0]
		local = strings.ReplaceAll(local, ".", "")
		rec[local+"@"+domain] = true
	}
	return len(rec)
}
