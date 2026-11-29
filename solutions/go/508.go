// 508. Find Most Frequent Subtree Sum
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 后序遍历计算每个子树和，用 map 统计频率，返回频率最高的所有子树和
func findFrequentTreeSum(root *TreeNode) []int {
    if root == nil {
        return []int{}
    }
    dic := map[int]int{}
    mx := 0
    var traverse func(node *TreeNode) int
    traverse = func(node *TreeNode) int {
        if node == nil {
            return 0
        }
        sm := traverse(node.Left) + traverse(node.Right) + node.Val
        dic[sm]++
        if dic[sm] > mx {
            mx = dic[sm]
        }
        return sm
    }
    traverse(root)

    res := []int{}
    for k, v := range dic {
        if v == mx {
            res = append(res, k)
        }
    }
    return res
}
