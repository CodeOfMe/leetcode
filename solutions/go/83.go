// 83. Remove Duplicates from Sorted List
package sol

type ListNode struct {
    Val  int
    Next *ListNode
}

// 删除排序链表中重复的元素，每个元素只保留一次
func deleteDuplicates(head *ListNode) *ListNode {
    cur := head    // 当前指针，与 root 同起点
    root := head   // 记录头结点

    for head != nil { // 遍历链表
        if head.Val != cur.Val { // 当前节点值与 cur 不等
            cur.Next = head
            cur = head // 更新 cur 指向并移动到 head 位置
        }
        head = head.Next
        cur.Next = head // 移动 head 指针
    }

    return root // 返回新的头结点
}
