// 671. Second Minimum Node In a Binary Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// dfs 深度优先搜索，更新严格大于根值的第二小值
func dfs(node *TreeNode, rootVal int, sec *int) {
    if node == nil {
        return
    }
    dfs(node.Left, rootVal, sec)
    dfs(node.Right, rootVal, sec)
    if rootVal < node.Val && node.Val < *sec {
        *sec = node.Val
    }
}

func findSecondMinimumValue(root *TreeNode) int {
    sec := -1
    if root != nil {
        sec = 1<<31 - 1 // 用 int 最大值充当正无穷
        dfs(root, root.Val, &sec)
    }
    if sec == 1<<31-1 {
        return -1
    }
    return sec
}
