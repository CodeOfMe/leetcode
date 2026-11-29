// 1145. Binary Tree Coloring Game
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

func btreeGameWinningMove(root *TreeNode, n int, x int) bool {
    c := [2]int{} // 目标节点 x 的左右子树节点数
    // 递归统计每个子树节点数，找到值为 x 的节点记录其左右子树大小
    var count func(node *TreeNode) int
    count = func(node *TreeNode) int {
        if node == nil {
            return 0
        }
        l := count(node.Left)
        r := count(node.Right)
        if node.Val == x {
            c[0], c[1] = l, r
        }
        return l + r + 1
    }
    totalNodes := count(root)
    // 剩余部分（非 x 所在子树）= total - c[0] - c[1] - 1
    rest := totalNodes - c[0] - c[1] - 1
    maxSub := c[0]
    if c[1] > maxSub {
        maxSub = c[1]
    }
    if rest > maxSub {
        maxSub = rest
    }
    return totalNodes/2 < maxSub
}
