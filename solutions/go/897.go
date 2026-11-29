// 897. Increasing Order Search Tree
package sol

// 单文件编译检查，故在此定义最小节点结构
type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// 递归重构为右链单调递增树，tail 为重排后应接的尾
func increasingBST(root *TreeNode) *TreeNode {
	return increasingBSTTail(root, nil)
}

func increasingBSTTail(root, tail *TreeNode) *TreeNode {
	if root == nil {
		return tail // 空节点返回尾节点
	}
	res := increasingBSTTail(root.Left, root) // 先处理左子树
	root.Left = nil                           // 清除左指针保证单调
	root.Right = increasingBSTTail(root.Right, tail) // 处理右子树并接上 tail
	return res
}
