// 863. All Nodes Distance K in Binary Tree
package sol

// TreeNode 二叉树节点（题面需要，在文件内定义）
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 邻接表：父子双向连边
func build(node *TreeNode, adj map[*TreeNode][]*TreeNode) {
    if node.Left != nil {
        adj[node] = append(adj[node], node.Left)
        adj[node.Left] = append(adj[node.Left], node)
        build(node.Left, adj)
    }
    if node.Right != nil {
        adj[node] = append(adj[node], node.Right)
        adj[node.Right] = append(adj[node.Right], node)
        build(node.Right, adj)
    }
}

// dfs2 查找距离 target 为 K 的节点，d 为当前深度
func dfs2(node *TreeNode, d, K int, adj map[*TreeNode][]*TreeNode, visited map[*TreeNode]bool, res *[]int) {
    if d < K {
        visited[node] = true
        for _, v := range adj[node] {
            if !visited[v] {
                dfs2(v, d+1, K, adj, visited, res)
            }
        }
        delete(visited, node) // 回溯
    } else {
        *res = append(*res, node.Val)
    }
}

// 返回所有与 target 距离为 K 的节点值
func distanceK(root *TreeNode, target *TreeNode, K int) []int {
    adj := map[*TreeNode][]*TreeNode{}
    build(root, adj)
    visited := map[*TreeNode]bool{}
    res := []int{}
    dfs2(target, 0, K, adj, visited, &res)
    return res
}
