// 1026. Maximum Difference Between Node and Ancestor
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// maxAncestorDiff 返回子树的 (最小值, 最大值)，沿途用祖先差更新 res
func maxAncestorDiff(root *TreeNode) int {
	res := 0
	var dfs func(*TreeNode) (int, int)
	dfs = func(node *TreeNode) (int, int) {
		mx, mn := node.Val, node.Val

		if node.Left != nil {
			lMn, lMx := dfs(node.Left)
			if lMx > mx {
				mx = lMx
			}
			if lMn < mn {
				mn = lMn
			}
			d1, d2 := abs(lMn-node.Val), abs(lMx-node.Val)
			if d1 > res {
				res = d1
			}
			if d2 > res {
				res = d2
			}
		}

		if node.Right != nil {
			rMn, rMx := dfs(node.Right)
			if rMx > mx {
				mx = rMx
			}
			if rMn < mn {
				mn = rMn
			}
			d1, d2 := abs(rMn-node.Val), abs(rMx-node.Val)
			if d1 > res {
				res = d1
			}
			if d2 > res {
				res = d2
			}
		}

		return mn, mx
	}
	dfs(root)
	return res
}

func abs(x int) int {
	if x < 0 {
		return -x
	}
	return x
}
