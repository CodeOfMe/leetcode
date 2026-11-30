// 237. Delete Node in a Linked List
impl Solution {
    // 删除链表中的节点：把当前节点的值设为下一节点的值，然后跳过下一节点，
    // 相当于移除了下一节点（无法访问前驱节点时的经典做法）。
    pub fn delete_node(node: Option<Box<ListNode>>) {
        if let Some(mut n) = node {
            if let Some(mut next) = n.next {
                n.val = next.val;            // 将当前节点值设为下一节点值
                n.next = next.next.take();   // 跳过下一节点，直接指向后继节点
            }
        }
    }
}
