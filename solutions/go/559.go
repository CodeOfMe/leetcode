// 559. Maximum Depth of N-ary Tree
package sol

// N 叉树节点
type Node struct {
	Val      int
	Children []*Node
}

// 递归求最大深度：叶子返回 1，否则 1 + 各子树最大深度
func maxDepth(root *Node) int {
	if root == nil {
		return 0
	}
	best := 1 // 当前层至少贡献 1
	for _, c := range root.Children {
		if d := 1 + maxDepth(c); d > best {
			best = d
		}
	}
	return best
}
