// 445. Add Two Numbers II
impl Solution {
    // 用栈把链表顺序反转后从低位相加，构建新链表（忠实还原 Python 的栈式加法）
    pub fn add_two_numbers(l1: Option<Box<ListNode>>, l2: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        let mut s1 = Vec::new();
        let mut s2 = Vec::new();
        let mut p = l1.as_ref();
        while let Some(n) = p { s1.push(n.val); p = n.next.as_ref(); }
        let mut p = l2.as_ref();
        while let Some(n) = p { s2.push(n.val); p = n.next.as_ref(); }

        if s1.len() < s2.len() { std::mem::swap(&mut s1, &mut s2); } // 保证 s1 不短于 s2

        let mut residual = 0; // 进位
        let mut s3 = Vec::new();
        while let Some(mut d) = s1.pop() {
            d += residual;
            if let Some(e) = s2.pop() { d += e; }
            s3.push(d % 10);
            residual = d / 10;
        }

        // s3 存的是低位在前；逐个前插得到高位在前的正向链表
        let mut head: Option<Box<ListNode>> = None;
        for &d in &s3 {
            head = Some(Box::new(ListNode { val: d, next: head }));
        }
        if residual == 1 {
            head = Some(Box::new(ListNode { val: 1, next: head }));
        }
        head
    }
}
