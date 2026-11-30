// 95. Unique Binary Search Trees II
package sol

// TreeNode 二叉树节点
type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// 深度优先，构造值域 [l, r] 上的所有 BST
func dfs(l, r int) []*TreeNode {
	if r < l {
		return []*TreeNode{nil} // 边界条件：空节点
	}

	arr := []*TreeNode{}
	for m := l; m <= r; m++ { // 枚举每个可能的根节点值
		left := dfs(l, m-1)  // 左子树的所有情况
		right := dfs(m+1, r) // 右子树的所有情况

		for _, lNode := range left {
			for _, rNode := range right {
				newTree := &TreeNode{Val: m} // 构造新的根节点
				newTree.Left = lNode         // 左子树连接到新节点
				newTree.Right = rNode        // 右子树连接到新节点
				arr = append(arr, newTree)   // 收集所有可能的树结构
			}
		}
	}
	return arr
}

// 生成 1..n 的所有结构不同的二叉搜索树
func generateTrees(n int) []*TreeNode {
	result := dfs(1, n)
	// 如果结果中只有一个空节点，返回空列表；否则返回所有树结构
	if len(result) == 1 && result[0] == nil {
		return []*TreeNode{}
	}
	return result
}
