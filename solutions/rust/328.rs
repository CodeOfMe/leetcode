// 328. 奇偶链表
impl Solution {
    // 将奇数位置节点和偶数位置节点分离，奇数段在前偶数段在后。
    // Rust 链表是拥有所有权的，原地指针改写不自然，这里收集值后按奇偶重排再重建。
    pub fn odd_even_list(head: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        // 收集所有节点的值
        let mut vals: Vec<i32> = Vec::new();
        let mut cur = head.as_ref();
        while let Some(node) = cur {
            vals.push(node.val);
            cur = node.next.as_ref();
        }

        // 先放奇数位置（下标 0,2,4...），再放偶数位置（下标 1,3,5...）
        let mut order: Vec<i32> = Vec::with_capacity(vals.len());
        let mut i = 0;
        while i < vals.len() {
            order.push(vals[i]);
            i += 2;
        }
        let mut i = 1;
        while i < vals.len() {
            order.push(vals[i]);
            i += 2;
        }

        // 重建链表
        let mut dummy = Box::new(ListNode { val: 0, next: None });
        {
            let mut tail = &mut dummy;
            for v in order {
                tail.next = Some(Box::new(ListNode { val: v, next: None }));
                tail = tail.next.as_mut().unwrap();
            }
        }
        dummy.next
    }
}
