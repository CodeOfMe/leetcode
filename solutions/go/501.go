// 501. Mode in Binary Search Tree
package sol

// 树节点最小定义（如题面需要）
type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

func findMode(root *TreeNode) []int {
    // 先序遍历统计频次（按首次出现顺序保存键），再取频次等于最大频次的所有值。
    var keys []int
    freq := map[int]int{}
    var traverse func(*TreeNode)
    traverse = func(node *TreeNode) {
        if node == nil {
            return
        }
        if _, ok := freq[node.Val]; !ok {
            keys = append(keys, node.Val)
        }
        freq[node.Val]++
        traverse(node.Left)
        traverse(node.Right)
    }
    traverse(root)
    mx := 0
    for _, v := range freq {
        if v > mx {
            mx = v
        }
    }
    res := []int{}
    for _, k := range keys {
        if freq[k] == mx {
            res = append(res, k)
        }
    }
    return res
}
