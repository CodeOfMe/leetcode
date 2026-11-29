// 21. Merge Two Sorted Lists
package sol

// ListNode 链表节点
type ListNode struct {
    Val  int
    Next *ListNode
}

// 递归合并：取较小节点，剩余部分继续递归（忠实还原 Python）
func mergeTwoLists(l1 *ListNode, l2 *ListNode) *ListNode {
    if l1 == nil {
        return l2 // 如果 l1 为空，返回 l2
    }
    if l2 == nil {
        return l1 // 如果 l2 为空，返回 l1
    }
    if l1.Val < l2.Val {
        l1.Next = mergeTwoLists(l1.Next, l2) // 递归合并剩余部分
        return l1
    } else {
        l2.Next = mergeTwoLists(l1, l2.Next)
        return l2
    }
}
