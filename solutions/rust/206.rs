// 206. Reverse Linked List
impl Solution {
    // 递归反转，pre 记录反转时的前驱节点
    fn reverse_helper(head: Option<Box<ListNode>>, pre: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        match head {
            Some(mut node) => {
                let nex = node.next.take(); // 记录下一个节点
                node.next = pre;            // 修改当前节点指向前驱节点
                if nex.is_some() {
                    Self::reverse_helper(nex, Some(node)) // 递归反转剩余链表
                } else {
                    Some(node)
                }
            }
            None => pre,
        }
    }

    pub fn reverse_list(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        Self::reverse_helper(head, None)
    }
}
