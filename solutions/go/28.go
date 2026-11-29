// 28. Implement strStr()
package sol
import "strings"

// 用 strings.Index 查找 needle 在 haystack 中的起始索引，找不到返回 -1
func strStr(haystack string, needle string) int {
	return strings.Index(haystack, needle)
}
