// 331. Verify Preorder Serialization of a Binary Tree
package sol

import "strings"

// isValidSerialization 判断前序序列化（逗号分隔，'#' 表示空节点）能否构成有效二叉树
func isValidSerialization(preorder string) bool {
	stack := []string{}

	for _, tok := range strings.Split(preorder, ",") {
		// 将当前 token 压入栈中
		stack = append(stack, tok)

		// 当栈顶两个元素都是 '#' 时，凑成一个完整子树，进行归约
		for len(stack) > 1 && stack[len(stack)-1] == "#" && stack[len(stack)-2] == "#" {
			stack = stack[:len(stack)-2] // 弹出栈顶的两个 '#'

			// 如果此时栈为空，则当前序列无法构成有效二叉树
			if len(stack) == 0 {
				return false
			}

			stack = stack[:len(stack)-1] // 弹出父节点
			stack = append(stack, "#")   // 压入 '#' 表示该节点的子树已处理完
		}
	}

	// 最终栈只应剩下一个 '#'，说明可构成有效二叉树
	return len(stack) == 1 && stack[0] == "#"
}
