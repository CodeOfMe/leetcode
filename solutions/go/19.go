// 19. Remove Nth Node From End of List
package sol

// ListNode 链表节点（LeetCode Go 签名用到，本地定义最小结构体）
type ListNode struct {
    Val  int
    Next *ListNode
}

// 哑结点 + 节点切片，定位倒数第 n 个节点的前驱后跳过它
func removeNthFromEnd(head *ListNode, n int) *ListNode {
    dummy := &ListNode{Val: 0}
    dummy.Next = head
    arr := []*ListNode{dummy}
    cur := head
    for cur != nil {
        arr = append(arr, cur)
        cur = cur.Next
    }
    // 倒数第 n 个节点的前驱是 arr[len-n-1]
    pre := arr[len(arr)-n-1]
    pre.Next = pre.Next.Next
    return dummy.Next
}
