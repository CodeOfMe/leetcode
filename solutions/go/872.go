// 872. Leaf-Similar Trees
package sol

// TreeNode 二叉树节点（题面需要，在文件内定义）
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// dfs 收集叶子节点值（按从左到右顺序）
func dfs872(node *TreeNode, arr *[]int) {
    if node != nil {
        if node.Left == nil && node.Right == nil {
            *arr = append(*arr, node.Val) // 叶子节点
        }
        dfs872(node.Left, arr)
        dfs872(node.Right, arr)
    }
}

// 判断两棵树的叶子序列是否相同
func leafSimilar(root1 *TreeNode, root2 *TreeNode) bool {
    var a1, a2 []int
    dfs872(root1, &a1)
    dfs872(root2, &a2)
    if len(a1) != len(a2) {
        return false
    }
    for i := range a1 {
        if a1[i] != a2[i] {
            return false
        }
    }
    return true
}
