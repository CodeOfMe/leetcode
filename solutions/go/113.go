// 113. Path Sum II
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// traverse 先序遍历，residue 为根到父节点的和，命中则把 path 副本入结果
func traverse(node *TreeNode, path []int, residue, target int, res *[][]int) {
    if node == nil {
        return
    }
    // path + [node.Val] 形成新路径
    q := make([]int, len(path)+1)
    copy(q, path)
    q[len(path)] = node.Val
    if node.Left == nil && node.Right == nil && residue+node.Val == target {
        *res = append(*res, q) // 命中，整条路径入结果
        return
    }
    traverse(node.Left, q, residue+node.Val, target, res)
    traverse(node.Right, q, residue+node.Val, target, res)
}

// pathSum 查找所有根到叶子且路径和等于 targetSum 的路径
func pathSum(root *TreeNode, targetSum int) [][]int {
    res := [][]int{}
    traverse(root, []int{}, 0, targetSum, &res)
    return res
}
