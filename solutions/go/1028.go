// 1028. Recover a Tree From Preorder Traversal
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// 解析前序字符串：每个节点前导 '-' 的个数即其深度。用 stack[d] 记录深度 d 的节点，
// 新节点挂到 stack[d-1] 的 left（空）或 right（非空）。
func recoverFromPreorder(S string) *TreeNode {
	n := len(S)
	stack := make([]*TreeNode, n+1)
	var root *TreeNode
	i := 0
	for i < n {
		depth := 0
		for i < n && S[i] == '-' {
			depth++
			i++
		}
		val := 0
		for i < n && S[i] >= '0' && S[i] <= '9' {
			val = val*10 + int(S[i]-'0')
			i++
		}
		node := &TreeNode{Val: val}
		if depth == 0 {
			root = node
		} else {
			parent := stack[depth-1]
			if parent.Left == nil {
				parent.Left = node
			} else {
				parent.Right = node
			}
		}
		stack[depth] = node
	}
	return root
}
