// 129. Sum Root to Leaf Numbers
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// traverse DFS 累加路径数值：每下一层 cur*10+node.Val，叶子处计入 res
func traverse(node *TreeNode, cur int, res *int) {
    if node == nil {
        return
    }
    cur = cur*10 + node.Val
    if node.Left == nil && node.Right == nil {
        *res += cur // 叶子：把路径数值加入结果
        return
    }
    traverse(node.Left, cur, res)
    traverse(node.Right, cur, res)
}

// sumNumbers 计算根到各叶子所组成数字之和
func sumNumbers(root *TreeNode) int {
    res := 0
    traverse(root, 0, &res)
    return res
}
