// 968. 监控二叉树 (Binary Tree Cameras)
package sol

// TreeNode968 二叉树节点
type TreeNode968 struct {
	Val   int
	Left  *TreeNode968
	Right *TreeNode968
}

// minCameraCover968 计算覆盖所有节点所需的最少摄像头数量
func minCameraCover968(root *TreeNode968) int {
	res := 0

	// dfs 返回状态: 0=未覆盖 1=有摄像头 2=已被覆盖
	var dfs func(node *TreeNode968) int
	dfs = func(node *TreeNode968) int {
		if node == nil {
			return 2 // 空节点，状态为可覆盖
		}
		left := dfs(node.Left)
		right := dfs(node.Right)

		// 左右子树中有未覆盖的，需要装一个摄像头
		if left == 0 || right == 0 {
			res++
			return 1
		}
		// 左右子树至少有一个装了摄像头，当前节点被覆盖
		if left == 1 || right == 1 {
			return 2
		}
		// 否则当前节点未被覆盖
		return 0
	}

	// 根节点自身未被覆盖时需额外增加一个摄像头
	if dfs(root) == 0 {
		res++
	}
	return res
}
