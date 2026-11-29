// 783. Minimum Distance Between BST Nodes
package sol

import "math"

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

type bstRes struct {
	best, mn, mx float64
}

// 深度优先搜索：空节点返回 (inf, inf, -inf) 表示不存在差值与边界
// 返回三元组：子树内最小差值、子树最小值、子树最大值
func dfs(node *TreeNode) bstRes {
	if node == nil {
		return bstRes{math.Inf(1), math.Inf(1), math.Inf(-1)}
	}
	l := dfs(node.Left)
	r := dfs(node.Right)

	// 当前节点与左子树最大值的差、与右子树最小值的差，连同左右子树内部最小差
	best := min(min(l.best, float64(node.Val)-l.mx), min(r.best, r.mn-float64(node.Val)))
	mn := min(l.mn, float64(node.Val))
	mx := max(r.mx, float64(node.Val))
	return bstRes{best, mn, mx}
}

// 二叉查找树中任意两节点间的最小差值
func minDiffInBST(root *TreeNode) float64 {
	return dfs(root).best
}
