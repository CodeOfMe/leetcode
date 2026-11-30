// 975. Odd Even Jump
impl Solution {
    pub fn odd_even_jumps(a: Vec<i32>) -> i32 {
        let n = a.len();
        // 单调栈：按 sign 方向排序后，为每个位置找到 next 索引。
        let build = |sign: i32, out: &mut Vec<usize>, a: &Vec<i32>| {
            let mut ord: Vec<usize> = (0..n).collect();
            ord.sort_by(|&i, &j| {
                if a[i] != a[j] {
                    if sign == 1 {
                        a[i].cmp(&a[j])
                    } else {
                        a[j].cmp(&a[i])
                    }
                } else {
                    i.cmp(&j)
                }
            });
            let mut stack: Vec<usize> = Vec::new();
            for &i in &ord {
                while !stack.is_empty() && *stack.last().unwrap() < i {
                    out[stack.pop().unwrap()] = i;
                }
                stack.push(i);
            }
        };
        let mut next_higher = vec![0usize; n];
        let mut next_lower = vec![0usize; n];
        build(1, &mut next_higher, &a);
        build(-1, &mut next_lower, &a);

        // 反向 DP：higher/lower 表示奇/偶跳能否从该位置到达终点
        let mut higher = vec![0i32; n];
        let mut lower = vec![0i32; n];
        higher[n - 1] = 1;
        lower[n - 1] = 1;
        let mut total = 1;
        for i in (0..n - 1).rev() {
            higher[i] = lower[next_higher[i]];
            lower[i] = higher[next_lower[i]];
            total += higher[i];
        }
        total
    }
}
