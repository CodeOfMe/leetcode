// 530. Minimum Absolute Difference in BST
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

const (
	gMaxInt = int(^uint(0) >> 1)
	gMinInt = -gMaxInt - 1
)

// 忠实移植 Python：dfs 返回子树 (最小值, 最大值)，空树返回 (+inf, -inf)，res 记录最小差。
// 空子树哨兵参与差值时用 int64 防溢出。
var res530 int64

func dfs530(node *TreeNode) (int, int) {
	if node == nil {
		return gMaxInt, gMinInt
	}
	lMn, lMx := dfs530(node.Left)
	rMn, rMx := dfs530(node.Right)
	a := int64(node.Val) - int64(lMx)
	b := int64(rMn) - int64(node.Val)
	if a < res530 {
		res530 = a
	}
	if b < res530 {
		res530 = b
	}
	mn := node.Val
	if lMn < mn {
		mn = lMn
	}
	mx := node.Val
	if rMx > mx {
		mx = rMx
	}
	return mn, mx
}

func getMinimumDifference(root *TreeNode) int {
	res530 = int64(gMaxInt)
	dfs530(root)
	return int(res530)
}
