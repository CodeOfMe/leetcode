// 543. Diameter of Binary Tree
package sol

type TreeNode543 struct {
	Val   int
	Left  *TreeNode543
	Right *TreeNode543
}

// 忠实移植 Python：DFS 返回向下的最长路径长度，res 记录左右路径之和的最大值。
var res543 int

func traverse543(node *TreeNode543) int {
	if node == nil {
		return 0
	}
	left := traverse543(node.Left)
	right := traverse543(node.Right)
	if left+right > res543 {
		res543 = left + right
	}
	if left > right {
		return 1 + left
	}
	return 1 + right
}

func diameterOfBinaryTree(root *TreeNode543) int {
	res543 = 0
	traverse543(root)
	return res543
}
