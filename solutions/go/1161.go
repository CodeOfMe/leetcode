// 1161. Maximum Level Sum of a Binary Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 层序遍历，返回层和最大的层号（同和取最小层号）
func maxLevelSum(root *TreeNode) int {
    if root == nil {
        return 0
    }
    bestSum := -1 << 60
    bestLevel, level := 1, 0
    q := []*TreeNode{root}
    for len(q) > 0 {
        s := 0
        var nxt []*TreeNode
        for _, node := range q {
            s += node.Val
            if node.Left != nil {
                nxt = append(nxt, node.Left)
            }
            if node.Right != nil {
                nxt = append(nxt, node.Right)
            }
        }
        level++
        if s > bestSum {
            bestSum = s
            bestLevel = level
        }
        q = nxt
    }
    return bestLevel
}
