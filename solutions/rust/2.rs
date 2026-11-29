// 2. Add Two Numbers
impl Solution {
    pub fn add_two_numbers(mut l1: Option<Box<ListNode>>, mut l2: Option<Box<ListNode>>) -> Option<Box<ListNode>> {
        // 链表按逆序存数字，逐位相加并处理进位；Rust 链表有所有权，直接重建结果链表
        let mut left = 0; // 进位值
        let mut digits: Vec<i32> = Vec::new();
        while l1.is_some() || l2.is_some() || left != 0 {
            let mut sm = left; // 计算当前位的和
            if let Some(n) = &l1 { sm += n.val; }
            if let Some(n) = &l2 { sm += n.val; }
            left = sm / 10;    // 进位
            digits.push(sm % 10);
            // 移动指针，准备处理下一位
            l1 = match l1 { Some(mut n) => n.next.take(), None => None };
            l2 = match l2 { Some(mut n) => n.next.take(), None => None };
        }
        // digits 低位在前，倒序头插即可得到低位在前的结果链表
        let mut head: Option<Box<ListNode>> = None;
        for d in digits.iter().rev() {
            head = Some(Box::new(ListNode { val: *d, next: head }));
        }
        head // 返回真正的头节点
    }
}
