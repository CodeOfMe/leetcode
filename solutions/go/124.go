// 124. Binary Tree Maximum Path Sum
package sol

// TreeNode 二叉树节点（题面需要，故在文件内定义最小结构体）
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// res 记录全局最大路径和；dfs 返回以当前节点为端点向下的最大单边路径和
func dfs(node *TreeNode, res *int) int {
    if node == nil {
        return -1<<62
    }
    l := dfs(node.Left, res)
    r := dfs(node.Right, res)
    neg := -1 << 62
    // 以当前节点为端点的最大单边路径和
    mx := node.Val
    if l != neg && l+node.Val > mx {
        mx = l + node.Val
    }
    if r != neg && r+node.Val > mx {
        mx = r + node.Val
    }
    // 更新全局最大路径和（可含双边）
    cand := mx
    both := node.Val
    if l != neg {
        both += l
    }
    if r != neg {
        both += r
    }
    if both > cand {
        cand = both
    }
    if cand > *res {
        *res = cand
    }
    return mx
}

func maxPathSum(root *TreeNode) int {
    res := -1 << 62
    dfs(root, &res)
    return res
}
