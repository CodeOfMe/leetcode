// 662. Maximum Width of Binary Tree
package sol

type TreeNode struct {
    Val   int
    Left  *TreeNode
    Right *TreeNode
}

// 广度优先逐层遍历，按堆下标给节点编号（左=2*i-1，右=2*i）。
// 每层宽度 = 最右编号 - 最左编号 + 1，取最大。
func widthOfBinaryTree(root *TreeNode) int {
    if root == nil {
        return 0
    }
    nodes := []*TreeNode{root}
    idxs := []int64{1}
    var res int64 = 0
    for len(nodes) > 0 {
        mn := idxs[0]
        mx := idxs[len(idxs)-1]
        if mx-mn+1 > res {
            res = mx - mn + 1
        }
        var tmpNodes []*TreeNode
        var tmpIdx []int64
        for i, node := range nodes {
            pos := idxs[i]
            if node.Left != nil {
                tmpNodes = append(tmpNodes, node.Left)
                tmpIdx = append(tmpIdx, pos*2-1)
            }
            if node.Right != nil {
                tmpNodes = append(tmpNodes, node.Right)
                tmpIdx = append(tmpIdx, pos*2)
            }
        }
        nodes = tmpNodes
        idxs = tmpIdx
    }
    return int(res)
}
