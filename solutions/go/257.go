// 257. Binary Tree Paths
package sol

import (
    "fmt"
    "strings"
)

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// dfs 深度优先搜索，遇到叶子节点就记录一条完整路径
func dfs(node *TreeNode, arr []int, res *[]string) {
    if node.Left == nil && node.Right == nil {
        // 没有左右子节点，记录一条 "a->b->c" 形式的路径
        parts := make([]string, len(arr))
        for i, v := range arr {
            parts[i] = fmt.Sprintf("%d", v)
        }
        *res = append(*res, strings.Join(parts, "->"))
    }
    if node.Left != nil {
        dfs(node.Left, append(append([]int{}, arr...), node.Left.Val), res)
    }
    if node.Right != nil {
        dfs(node.Right, append(append([]int{}, arr...), node.Right.Val), res)
    }
}

func binaryTreePaths(root *TreeNode) []string {
    res := []string{}
    if root == nil {
        return res // 根为空直接返回
    }
    dfs(root, []int{root.Val}, &res)
    return res
}
