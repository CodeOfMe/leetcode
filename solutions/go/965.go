// 965. 单值二叉树 (Univalued Binary Tree)
package sol

// TreeNode 二叉树节点
type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// isUnivalTree 检查是否为单值二叉树
func isUnivalTree965(root *TreeNode) bool {
	// 如果根节点为空，返回 true
	if root == nil {
		return true
	}
	// 检查左、右子节点值是否等于根节点值
	if root.Left != nil && root.Left.Val != root.Val {
		return false
	}
	if root.Right != nil && root.Right.Val != root.Val {
		return false
	}
	// 递归检查左、右子树
	return isUnivalTree965(root.Left) && isUnivalTree965(root.Right)
}
