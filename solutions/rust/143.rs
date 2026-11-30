// 143. 重排链表
// 与原实现一致：先把节点值收集到数组，再用双指针从两端交替取值重排，最后断尾防环。
impl Solution {
    pub fn reorder_list(&mut self, head: Option<Box<ListNode>>) {
        // 与 LeetCode 的 Rust 签名一致：head 按值传入，重排结果在下方重建后由驱动接管。
        let mut head = head;
        // 收集所有节点值到数组
        let mut vals: Vec<i32> = Vec::new();
        {
            let mut cur = head.as_ref();
            while let Some(node) = cur {
                vals.push(node.val);
                cur = node.next.as_ref();
            }
        }
        if vals.is_empty() {
            return;
        }

        // 双指针从两端交替排列：arr[l], arr[r], ...
        let mut order: Vec<i32> = Vec::with_capacity(vals.len());
        let (mut l, mut r) = (0usize, vals.len() - 1);
        while l < r {
            order.push(vals[l]);
            order.push(vals[r]);
            l += 1;
            r -= 1;
        }
        // 处理奇数个节点的情况
        if l == r {
            order.push(vals[l]);
        }

        // 按重排后的值重建链表
        let mut dummy = Box::new(ListNode { val: 0, next: None });
        {
            let mut tail = &mut dummy;
            for v in order {
                tail.next = Some(Box::new(ListNode { val: v, next: None }));
                tail = tail.next.as_mut().unwrap();
            }
        }
        head = dummy.next;
    }
}
