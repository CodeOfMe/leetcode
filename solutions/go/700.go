// 700. Search in a Binary Search Tree
package sol

// TreeNode 二叉树节点（题面需要，故在文件内定义最小结构体）
type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// searchBST 二叉搜索树查找：目标小往左，大往右，否则返回当前节点
func searchBST(root *TreeNode, val int) *TreeNode {
	if root != nil && val < root.Val {
		return searchBST(root.Left, val)
	} else if root != nil && val > root.Val {
		return searchBST(root.Right, val)
	}
	return root
}
