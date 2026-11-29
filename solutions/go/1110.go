// 1110. Delete Nodes And Return Forest
package sol

// Definition for a binary tree node.
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// delNodes 后序遍历：删除黑名单节点时把它的子树根加入结果森林。
func delNodes(root *TreeNode, toDelete []int) []*TreeNode {
    res := []*TreeNode{}
    blacklist := map[int]bool{} // 转换为集合提高查找效率
    for _, v := range toDelete {
        blacklist[v] = true
    }

    // dfs 后序处理，返回当前节点是否被保留
    var dfs func(node, parent *TreeNode) bool
    dfs = func(node, parent *TreeNode) bool {
        if node == nil {
            return true
        }

        // 递归处理左右子树
        dfs(node.Left, node)
        dfs(node.Right, node)

        // 如果当前节点值在待删除集合中，进行删除操作
        if blacklist[node.Val] {
            if parent != nil && parent.Left == node {
                parent.Left = nil
            } else if parent != nil {
                parent.Right = nil
            }

            // 将子树加入结果集
            if node.Left != nil {
                res = append(res, node.Left)
            }
            if node.Right != nil {
                res = append(res, node.Right)
            }
            return false
        }
        return true
    }

    dfs(root, nil) // 从根节点开始搜索

    // 如果根节点不被删除，则加入结果集
    if root != nil && !blacklist[root.Val] {
        res = append(res, root)
    }
    return res
}
