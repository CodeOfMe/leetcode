// 234. Palindrome Linked List
package sol

type ListNode struct {
    Val  int
    Next *ListNode
}

// 快慢指针，同时把前半段原地反转，再与后半段逐值比较
func isPalindrome(head *ListNode) bool {
    r, fast, l := head, head, (*ListNode)(nil)
    for fast != nil && fast.Next != nil {
        fast = fast.Next.Next // 快指针每次走两步
        nxt := r.Next
        r.Next = l // 反转当前节点指向前驱
        l = r
        r = nxt
    }
    if fast != nil {
        r = r.Next // 奇数长度时跳过中间节点
    }

    for l != nil && r != nil && l.Val == r.Val {
        l = l.Next
        r = r.Next
    }
    return l == nil // 前半段被全部匹配掉即为回文
}
