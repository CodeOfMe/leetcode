// 142. 环形链表 II
// 与原实现一致：快慢指针找相遇点，再让 root 与 slow 同速前进，相遇处即入环点。
// 用裸指针还原快慢指针逻辑；LeetCode Rust 签名要求返回节点，这里返回入环点值的副本。
impl Solution {
    fn next_ptr(node: *const ListNode) -> *const ListNode {
        if node.is_null() {
            return std::ptr::null();
        }
        match unsafe { &*node }.next.as_ref() {
            Some(n) => &**n as *const ListNode,
            None => std::ptr::null(),
        }
    }

    pub fn detect_cycle(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let null: *const ListNode = std::ptr::null();
        let mut fast: *const ListNode = match head.as_ref() {
            Some(n) => &**n,
            None => return None,
        };
        let mut slow = fast;
        let mut root = fast;

        while !fast.is_null() && !Self::next_ptr(fast).is_null() {
            slow = Self::next_ptr(slow); // 慢指针每次一步
            fast = Self::next_ptr(Self::next_ptr(fast)); // 快指针每次两步
            if std::ptr::eq(slow, fast) {
                // root 与 slow 同速前进直到相遇
                while !std::ptr::eq(root, slow) {
                    root = Self::next_ptr(root);
                    slow = Self::next_ptr(slow);
                }
                let val = unsafe { (*root).val };
                return Some(Box::new(ListNode { val, next: None }));
            }
        }
        let _ = null;
        None
    }
}
