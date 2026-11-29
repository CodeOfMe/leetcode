// 653. Two Sum IV - Input is a BST
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// findTarget 深度优先遍历，dic 记录已访问节点值；若存在两数之和为 k 返回 true
func findTarget(root *TreeNode, k int) bool {
	dic := map[int]bool{}
	var traverse func(node *TreeNode) bool
	traverse = func(node *TreeNode) bool {
		if node == nil {
			return false
		}
		diff := k - node.Val
		if dic[diff] {
			return true
		}
		dic[node.Val] = true
		return traverse(node.Left) || traverse(node.Right)
	}
	return traverse(root)
}
