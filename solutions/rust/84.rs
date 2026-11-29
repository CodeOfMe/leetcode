// 84. Largest Rectangle in Histogram
// 单调栈求柱状图中最大矩形面积
impl Solution {
    pub fn largest_rectangle_area(heights: Vec<i32>) -> i32 {
        let n = heights.len();
        // 末尾追加一个 0，确保栈里的元素最终都被处理
        let mut h = heights;
        h.push(0);

        // 单调递增栈，栈底放一个哨兵索引 -1
        let mut stack: Vec<i64> = vec![-1];
        let mut ans: i32 = 0;
        for i in 0..=n {
            // 当前高度小于栈顶高度时弹出并计算面积
            while *stack.last().unwrap() != -1 && h[i] < h[*stack.last().unwrap() as usize] {
                let height = h[stack.pop().unwrap() as usize];
                let width = i as i32 - *stack.last().unwrap() as i32 - 1;
                ans = ans.max(height * width);
            }
            stack.push(i as i64);
        }

        ans
    }
}
