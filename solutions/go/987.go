// 987. Vertical Order Traversal of a Binary Tree
package sol

import "sort"

// TreeNode 二叉树节点
type TreeNode987 struct {
    Val   int
    Left  *TreeNode987
    Right *TreeNode987
}

type node987 struct{ x, y, val int }

func dfs987(node *TreeNode987, x, y int, arr *[]node987) {
    if node == nil {
        return
    }
    *arr = append(*arr, node987{x, y, node.Val})
    dfs987(node.Left, x-1, y+1, arr)
    dfs987(node.Right, x+1, y+1, arr)
}

func verticalTraversal(root *TreeNode987) [][]int {
    var arr []node987
    dfs987(root, 0, 0, &arr)
    // 按 x，再 y，再 val 排序
    sort.Slice(arr, func(i, j int) bool {
        if arr[i].x != arr[j].x {
            return arr[i].x < arr[j].x
        }
        if arr[i].y != arr[j].y {
            return arr[i].y < arr[j].y
        }
        return arr[i].val < arr[j].val
    })
    res := [][]int{}
    // 按 x 分组
    for i := 0; i < len(arr); {
        j := i
        for j < len(arr) && arr[j].x == arr[i].x {
            j++
        }
        g := []int{}
        for k := i; k < j; k++ {
            g = append(g, arr[k].val)
        }
        res = append(res, g)
        i = j
    }
    return res
}
