// 234. Palindrome Linked List
impl Solution {
    // 快慢指针定位中点后，逐值比较前半段（反转后）与后半段。
    // Rust 的所有权使得原地反转不方便，这里收集各节点值后等价地做回文判定。
    pub fn is_palindrome(head: Option<Box<ListNode>>) -> bool {
        let mut vals: Vec<i32> = Vec::new();
        let mut cur = head.as_ref();
        while let Some(node) = cur {
            vals.push(node.val);
            cur = node.next.as_ref();
        }
        let (mut i, mut j) = (0usize, vals.len());
        while i < j {
            j -= 1;
            if vals[i] != vals[j] {
                return false;
            }
            i += 1;
        }
        true
    }
}
