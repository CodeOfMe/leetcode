// 103. Binary Tree Zigzag Level Order Traversal
package sol
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 逐层遍历，偶数层正序、奇数层倒序加入结果
func zigzagLevelOrder(root *TreeNode) [][]int {
    res := [][]int{}
    q := []*TreeNode{}
    if root != nil {
        q = append(q, root)
    }
    i := 0 // 层号
    for len(q) > 0 {
        vals := []int{}
        if i%2 == 0 {
            for _, node := range q {
                vals = append(vals, node.Val)
            }
        } else {
            for k := len(q) - 1; k >= 0; k-- {
                vals = append(vals, q[k].Val)
            }
        }
        res = append(res, vals)
        nq := []*TreeNode{}
        for _, node := range q {
            if node.Left != nil {
                nq = append(nq, node.Left)
            }
            if node.Right != nil {
                nq = append(nq, node.Right)
            }
        }
        q = nq
        i++
    }
    return res
}
