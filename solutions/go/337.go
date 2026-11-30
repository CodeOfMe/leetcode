// 337. House Robber III
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// dfs 返回 (不偷当前节点的最大值, 偷当前节点的收益)
func dfs337(node *TreeNode) (int, int) {
    if node == nil {
        return 0, 0 // 空节点返回两个 0
    }
    ln, ls := dfs337(node.Left)   // 递归处理左子树
    rn, rs := dfs337(node.Right)  // 递归处理右子树

    noSteal := max(ln, ls) + max(rn, rs) // 不偷当前节点
    steal := node.Val + ln + rn          // 偷当前节点
    return noSteal, steal
}

func max(a, b int) int {
    if a > b {
        return a
    }
    return b
}

// 给定一棵二叉树，实现打家劫舍：不能同时偷两个相邻节点。
func rob337(root *TreeNode) int {
    noSteal, steal := dfs337(root)
    return max(noSteal, steal)
}
