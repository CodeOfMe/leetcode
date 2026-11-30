// 222. Count Complete Tree Nodes
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// getDepth 沿左子链获取树的深度
func getDepth(root *TreeNode) int {
	if root == nil {
		return 0
	}
	return 1 + getDepth(root.Left)
}

// countNodes 计算节点总数：左右深度相同则左子树为满树，否则右子树为满树
func countNodes(root *TreeNode) int {
	if root == nil {
		return 0
	}
	l := getDepth(root.Left)
	r := getDepth(root.Right)
	if l == r {
		return (1 << l) + countNodes(root.Right)
	}
	return (1 << r) + countNodes(root.Left)
}
