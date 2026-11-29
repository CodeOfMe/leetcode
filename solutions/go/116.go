// 116. Populating Next Right Pointers in Each Node
package sol

type Node struct {
    Val   int
    Left  *Node
    Right *Node
    Next  *Node
}

type queueItem struct {
    node *Node
    pos  int
}

// connect 队列层序遍历，记录上一节点及其层级；同层则 prev->Next 指向当前
func connect(root *Node) *Node {
    if root == nil {
        return root
    }
    q := []queueItem{{root, 1}}
    var prev *Node
    prevPos := 0
    for len(q) > 0 {
        curr, pos := q[0].node, q[0].pos
        q = q[1:]
        // 非首个且与上一节点同层，则连接
        if prev != nil && prevPos == pos {
            prev.Next = curr
        }
        prev, prevPos = curr, pos
        if curr.Left != nil {
            q = append(q, queueItem{curr.Left, pos + 1})
        }
        if curr.Right != nil {
            q = append(q, queueItem{curr.Right, pos + 1})
        }
    }
    return root
}
