// 993. Cousins in Binary Tree
package sol

// TreeNode definition for a binary tree node.
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

func isCousins(root *TreeNode, x int, y int) bool {
    // DFS 找出目标节点的深度与父节点。
    var dfs func(node, parent *TreeNode, depth, target int) (int, *TreeNode, bool)
    dfs = func(node, parent *TreeNode, depth, target int) (int, *TreeNode, bool) {
        if node == nil {
            return 0, nil, false
        }
        if node.Val == target {
            return depth, parent, true
        }
        if d, p, ok := dfs(node.Left, node, depth+1, target); ok {
            return d, p, true
        }
        return dfs(node.Right, node, depth+1, target)
    }
    dx, px, fx := dfs(root, nil, 0, x)
    dy, py, fy := dfs(root, nil, 0, y)
    return fx && fy && dx == dy && px != py
}
