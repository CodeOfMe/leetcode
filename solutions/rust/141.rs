// 141. 环形链表
// 与原实现一致：快慢指针，慢指针从头开始，快指针从第二个节点开始，相遇则有环。
// Rust 链表无法真正成环，用裸指针做身份比较来忠实还原快慢指针逻辑。
impl Solution {
    // 取节点的 next 裸指针；为空返回 null
    fn next_ptr(node: *const ListNode) -> *const ListNode {
        if node.is_null() {
            return std::ptr::null();
        }
        match unsafe { &*node }.next.as_ref() {
            Some(n) => &**n as *const ListNode,
            None => std::ptr::null(),
        }
    }

    pub fn has_cycle(head: Option<Box<ListNode>>) -> bool {
        let mut slow: *const ListNode = match head.as_ref() {
            Some(n) => &**n,
            None => return false,
        };
        let mut fast: *const ListNode = Self::next_ptr(slow);

        while !slow.is_null() && !fast.is_null() {
            if std::ptr::eq(slow, fast) {
                return true;
            }
            slow = Self::next_ptr(slow);
            fast = Self::next_ptr(Self::next_ptr(fast));
        }
        false
    }
}
