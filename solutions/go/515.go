// 515. Find Largest Value in Each Tree Row
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 给定二叉树根节点，返回每一层中的最大值。逐层 BFS，每层取节点值的最大值。
func largestValues(root *TreeNode) []int {
    res := []int{}
    q := []*TreeNode{}
    if root != nil {
        q = append(q, root)
    }
    for len(q) > 0 {
        mx := q[0].Val
        for _, node := range q {
            if node.Val > mx {
                mx = node.Val
            }
        }
        res = append(res, mx) // 当前层最大值
        var next []*TreeNode
        for _, node := range q {
            if node.Left != nil {
                next = append(next, node.Left)
            }
            if node.Right != nil {
                next = append(next, node.Right)
            }
        }
        q = next
    }
    return res
}
