// 687. Longest Univalue Path
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

func longestUnivaluePath(root *TreeNode) int {
	longest := 0
	var traverse func(node *TreeNode) int
	traverse = func(node *TreeNode) int {
		if node == nil {
			return 0
		}
		leftLen := traverse(node.Left)
		rightLen := traverse(node.Right)
		left := 0
		if node.Left != nil && node.Left.Val == node.Val {
			left = leftLen + 1
		}
		right := 0
		if node.Right != nil && node.Right.Val == node.Val {
			right = rightLen + 1
		}
		if left+right > longest {
			longest = left + right
		}
		if left > right {
			return left
		}
		return right
	}
	traverse(root)
	return longest
}
