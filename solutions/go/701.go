// 701. Insert into a Binary Search Tree
package sol

// TreeNode 二叉树节点（题面需要，故在文件内定义最小结构体）
type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// insertIntoBST 递归下探到空位再创建新节点，原树就地修改并返回根
func insertIntoBST(root *TreeNode, val int) *TreeNode {
	if root == nil {
		return &TreeNode{Val: val}
	}
	if root.Val > val {
		root.Left = insertIntoBST(root.Left, val)
	} else if root.Val < val {
		root.Right = insertIntoBST(root.Right, val)
	}
	return root
}
