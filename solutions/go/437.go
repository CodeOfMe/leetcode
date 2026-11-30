// 437. Path Sum III
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 寻找二叉树中和为 target 的路径数量。
// dic[node] 保存以该节点结尾的所有路径和，递归时把父节点的路径和列表传下来。
func pathSum(root *TreeNode, targetSum int) int {
    res := 0
    var traverse func(node *TreeNode, parent []int)
    traverse = func(node *TreeNode, parent []int) {
        if node == nil {
            return
        }
        cur := make([]int, 0, len(parent)+1)
        cur = append(cur, node.Val)
        if node.Val == targetSum {
            res++
        }
        for _, p := range parent {
            v := p + node.Val
            cur = append(cur, v)
            if v == targetSum {
                res++
            }
        }
        traverse(node.Left, cur)
        traverse(node.Right, cur)
    }
    traverse(root, nil)
    return res
}
