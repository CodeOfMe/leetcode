// 61. Rotate List
impl Solution {
    pub fn rotate_right(head: Option<Box<ListNode>>, k: i32) -> Option<Box<ListNode>> {
        // 求长度后取有效旋转次数，把尾部 k 个节点移到头部
        let mut vals: Vec<i32> = Vec::new();
        let mut cur = &head;
        while let Some(node) = cur {
            vals.push(node.val);
            cur = &node.next;
        }
        let n = vals.len();
        if n <= 1 || k == 0 {
            return head;
        }
        let k = (k % n as i32) as usize;
        if k == 0 {
            return head;
        }
        // 向右旋转 k 位等价于尾部 k 个元素移到前面
        let split = n - k;
        vals[..].rotate_left(split);
        let mut head_opt: Option<Box<ListNode>> = None;
        for v in vals.into_iter().rev() {
            head_opt = Some(Box::new(ListNode { val: v, next: head_opt }));
        }
        head_opt
    }
}
