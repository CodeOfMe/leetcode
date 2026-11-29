// 82. Remove Duplicates from Sorted List II
package sol

type ListNode struct {
    Val  int
    Next *ListNode
}

// 删除链表中所有出现重复的元素，返回不含重复值节点的新链表头结点
func deleteDuplicates(head *ListNode) *ListNode {
    dummy := &ListNode{Val: 0} // 哑节点
    dummy.Next = head           // 哑节点指向原链表头结点

    var prev *ListNode          // 前一个节点
    prevNum := dummy            // 前一个节点的前驱节点

    for head != nil { // 遍历整个链表
        if prev != nil && prev.Val != head.Val {
            prevNum = prev // 更新前驱节点
        }

        if prev != nil && prev.Val == head.Val {
            for head.Next != nil && head.Next.Val == head.Val {
                head = head.Next // 跳过重复节点
            }
            head = head.Next
            prevNum.Next = head // 调整指针，跳过重复节点
        }

        prev = head // 更新前一个节点
        if head != nil {
            head = head.Next // 向后移动当前节点
        }
    }

    return dummy.Next // 返回新链表的头结点
}
