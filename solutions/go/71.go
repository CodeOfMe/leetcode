// 71. Simplify Path
package sol

import "strings"

func simplifyPath(path string) string {
	// 按 '/' 切分，用栈处理 '.' 与 '..'
	stack := []string{}
	for _, c := range strings.Split(path, "/") {
		if c == ".." {
			if len(stack) > 0 {
				stack = stack[:len(stack)-1]
			}
		} else if c != "" && c != "." {
			stack = append(stack, c)
		}
	}
	return "/" + strings.Join(stack, "/")
}
