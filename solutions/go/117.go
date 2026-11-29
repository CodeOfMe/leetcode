// 117. Populating Next Right Pointers in Each Node II
package sol

type Node struct {
    Val   int
    Left  *Node
    Right *Node
    Next  *Node
}

// connect 用虚拟头结点串起下一层，逐层用 Next 横向推进，O(1) 额外空间
func connect(root *Node) *Node {
    dummy := &Node{Val: -1} // 虚拟头结点，简化拼接
    tmp := dummy
    res := root
    for root != nil {
        for root != nil { // 遍历当前层所有节点
            if root.Left != nil {
                tmp.Next = root.Left
                tmp = tmp.Next
            }
            if root.Right != nil {
                tmp.Next = root.Right
                tmp = tmp.Next
            }
            root = root.Next
        }
        root = dummy.Next // 进入下一层首节点
        tmp = dummy
        dummy.Next = nil // 清空，准备下一轮
    }
    return res
}
