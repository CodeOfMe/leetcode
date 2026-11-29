// 979. Distribute Coins in Binary Tree
package sol

// TreeNode 二叉树节点
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// dfs 返回当前子树需要向外送出（或需要补足）的硬币数
func dfs979(node *TreeNode, ans *int) int {
    if node == nil {
        return 0
    }
    L := dfs979(node.Left, ans)
    R := dfs979(node.Right, ans)
    aL := L
    if aL < 0 {
        aL = -aL
    }
    aR := R
    if aR < 0 {
        aR = -aR
    }
    *ans += aL + aR
    return node.Val + L + R - 1
}

func distributeCoins(root *TreeNode) int {
    ans := 0
    dfs979(root, &ans)
    return ans
}
