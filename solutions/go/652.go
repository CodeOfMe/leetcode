// 652. Find Duplicate Subtrees
package sol

import (
	"strconv"
)

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

// findDuplicateSubtrees 把子树序列化为结构字符串，返回出现多次的子树首个根节点
func findDuplicateSubtrees(root *TreeNode) []*TreeNode {
	nodes := map[string][]*TreeNode{}
	var dfs func(node *TreeNode) string
	dfs = func(node *TreeNode) string {
		if node == nil {
			return "null"
		}
		structStr := strconv.Itoa(node.Val) + "," + dfs(node.Left) + "," + dfs(node.Right)
		nodes[structStr] = append(nodes[structStr], node)
		return structStr
	}
	dfs(root)

	var res []*TreeNode
	for _, list := range nodes {
		if len(list) > 1 {
			res = append(res, list[0])
		}
	}
	return res
}
