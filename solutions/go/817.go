// 817. Components in Linked List
package sol

type ListNode struct {
    Val  int
    Next *ListNode
}

// 统计链表里“连续在 G 中的节点段”的个数：遇到一段 G 节点算一个连通分量
func numComponents(head *ListNode, G []int) int {
    setG := map[int]bool{}
    for _, v := range G {
        setG[v] = true
    }
    numConnected := 0
    for head != nil {
        if !setG[head.Val] {
            head = head.Next
            continue
        }
        for head != nil && setG[head.Val] {
            head = head.Next
        }
        numConnected++
    }
    return numConnected
}
