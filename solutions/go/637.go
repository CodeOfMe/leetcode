// 637. Average of Levels in Binary Tree
package sol

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// averageOfLevels 广度优先逐层遍历，记录每层平均值
func averageOfLevels(root *TreeNode) []float64 {
	avg := []float64{}
	q := []*TreeNode{}
	if root != nil {
		q = append(q, root)
	}
	for len(q) > 0 {
		sm := 0
		for _, node := range q {
			sm += node.Val
		}
		avg = append(avg, float64(sm)/float64(len(q)))
		var nq []*TreeNode
		for _, node := range q {
			if node.Left != nil {
				nq = append(nq, node.Left)
			}
			if node.Right != nil {
				nq = append(nq, node.Right)
			}
		}
		q = nq
	}
	return avg
}
