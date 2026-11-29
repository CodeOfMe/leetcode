// 1038. Binary Search Tree to Greater Sum Tree
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// bstToGst 反的中序遍历，把 BST 原地转换成累加树。val 记录累加值。
func bstToGst(root *TreeNode) *TreeNode {
	var sum int
	var helper func(*TreeNode)
	helper = func(node *TreeNode) {
		if node == nil {
			return
		}
		if node.Right != nil {
			helper(node.Right)
		}
		sum += node.Val
		node.Val = sum
		if node.Left != nil {
			helper(node.Left)
		}
	}
	helper(root)
	return root
}
