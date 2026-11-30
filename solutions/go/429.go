// 429. N-ary Tree Level Order Traversal
package sol

// Node N 叉树节点
type Node struct {
	Val      int
	Children []*Node
}

// levelOrder 层序遍历（BFS）：q 为当前层节点，每层收集 val，
// 再把 children 展开为下一层，直到为空（对应 Python 的 any(q) 循环）。
func levelOrder(root *Node) [][]int {
	var ret [][]int
	if root == nil {
		return ret
	}
	q := []*Node{root}
	for len(q) > 0 {
		level := []int{}
		var next []*Node
		for _, node := range q {
			level = append(level, node.Val)
			for _, child := range node.Children {
				if child != nil {
					next = append(next, child)
				}
			}
		}
		ret = append(ret, level)
		q = next
	}
	return ret
}
