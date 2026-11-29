// 563. Binary Tree Tilt
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// 后序遍历：traverse 返回以 node 为根的子树节点值之和，
// 同时把左右子树和之差的绝对值累加到 tilt
func traverse(node *TreeNode, tilt *int) int {
	if node == nil {
		return 0
	}
	left := traverse(node.Left, tilt)   // 左子树值之和
	right := traverse(node.Right, tilt) // 右子树值之和
	diff := right - left
	if diff < 0 {
		diff = -diff
	}
	*tilt += diff // 累加当前节点倾斜度
	return node.Val + left + right // 当前子树值之和
}

func findTilt(root *TreeNode) int {
	tilt := 0
	traverse(root, &tilt)
	return tilt // 所有倾斜度之和
}
