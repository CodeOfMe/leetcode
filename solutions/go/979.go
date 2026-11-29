// 979. Distribute Coins in Binary Tree
package sol

// TreeNode 二叉树节点（题面需要，故在文件内定义最小结构体）
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// dfs 返回当前子树的硬币盈余（或亏缺），用闭包式指针累加总移动次数
func dfs979(node *TreeNode, ans *int) int {
    if node == nil {
        return 0
    }
    L := dfs979(node.Left, ans)
    R := dfs979(node.Right, ans)
    *ans += abs(L) + abs(R)
    return node.Val + L + R - 1
}

func abs(x int) int {
    if x < 0 {
        return -x
    }
    return x
}

func distributeCoins(root *TreeNode) int {
    ans := 0
    dfs979(root, &ans)
    return ans
}
