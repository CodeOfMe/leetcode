// 538. Convert BST to Greater Tree
package sol

// 538. Convert BST to Greater Tree
type TreeNode538 struct {
	Val   int
	Left  *TreeNode538
	Right *TreeNode538
}

// 忠实移植 Python：反序中序遍历（右->根->左），累加和 residue 更新节点值。
var residue538 int

func traverse538(node *TreeNode538) {
	if node == nil {
		return
	}
	traverse538(node.Right)
	node.Val += residue538
	residue538 = node.Val
	traverse538(node.Left)
}

func convertBST(root *TreeNode538) *TreeNode538 {
	residue538 = 0
	traverse538(root)
	return root
}
