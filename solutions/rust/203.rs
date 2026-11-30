// 203. Remove Linked List Elements
impl Solution {
    // 移除链表中的指定值节点
    pub fn remove_elements(head: Option<Box<ListNode>>, val: i32) -> Option<Box<ListNode>> {
        // 使用虚拟头节点简化边界情况处理（dummy 对应 Python 的 ListNode(None)）
        let mut dummy = Some(Box::new(ListNode { val: 0, next: head }));
        // prev 始终指向“下一个待写入位置”的 Option 槽
        let mut prev = &mut dummy;
        let mut curr = prev.as_mut().unwrap().next.take();

        while let Some(mut node) = curr {
            curr = node.next.take(); // 先摘下后继，便于决定去留
            if node.val != val {
                // 当前节点值不等于目标值，保留并移动 prev 到该节点
                prev.as_mut().unwrap().next = Some(node);
                prev = &mut prev.as_mut().unwrap().next;
            }
            // 当前节点值等于目标值则直接丢弃（跳过当前节点）
        }
        prev.as_mut().unwrap().next = None; // 截断尾部残留

        dummy.unwrap().next
    }
}
