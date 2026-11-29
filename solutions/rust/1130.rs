// 1130. Minimum Cost Tree From Leaf Values
impl Solution {
    pub fn mct_from_leaf_values(a: Vec<i32>) -> i32 {
        let mut res = 0i32;
        let mut stack: Vec<i32> = vec![i32::MAX]; // 哨兵，对应 float('inf')
        for a in a {
            while *stack.last().unwrap() <= a {
                // 栈顶 <= 当前元素则弹出，累加 mid * min(新栈顶, a)
                let mid = stack.pop().unwrap();
                res += mid * (*stack.last().unwrap()).min(a);
            }
            stack.push(a);
        }
        while stack.len() > 2 {
            // 剩余元素继续累加
            let mid = stack.pop().unwrap();
            res += mid * *stack.last().unwrap();
        }
        res
    }
}
