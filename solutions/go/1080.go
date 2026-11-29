// 1080. Insufficient Nodes in Root to Leaf Paths
package sol

// TreeNode 二叉树节点（题面需要，故在文件内定义最小结构体）
type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// 检查并修剪树，使得所有从根到叶的路径上的节点值之和至少为给定的限制。
func sufficientSubset(root *TreeNode, limit int) *TreeNode {
	if root.Left == nil && root.Right == nil {
		// 叶子节点：若其值不满足剩余限制则删除
		if root.Val < limit {
			return nil
		}
		return root
	}

	if root.Left != nil {
		// 递归处理左子树，并更新路径和
		root.Left = sufficientSubset(root.Left, limit-root.Val)
	}
	if root.Right != nil {
		// 递归处理右子树，并更新路径和
		root.Right = sufficientSubset(root.Right, limit-root.Val)
	}

	// 若左右子节点都被修剪掉，则该节点可被移除
	if root.Left != nil || root.Right != nil {
		return root
	}
	return nil
}
