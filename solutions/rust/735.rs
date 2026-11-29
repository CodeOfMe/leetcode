// 735. Asteroid Collision
impl Solution {
    pub fn asteroid_collision(asteroids: Vec<i32>) -> Vec<i32> {
        // 使用栈来模拟小行星碰撞的过程
        let mut stack: Vec<i32> = Vec::new();

        for asteroid in asteroids {
            // 将当前小行星加入栈中
            stack.push(asteroid);

            // 只要栈中有两个元素且满足左正右负的情况，就进行碰撞检查
            while stack.len() > 1
                && stack[stack.len() - 2] > 0
                && stack[stack.len() - 1] < 0
            {
                let last = stack[stack.len() - 1];
                let prev = stack[stack.len() - 2];
                if last.abs() > prev {
                    // 右侧小行星绝对值更大，左侧被摧毁
                    stack.remove(stack.len() - 2);
                } else if last.abs() == prev {
                    // 两者同时摧毁
                    stack.remove(stack.len() - 2);
                    stack.pop();
                } else {
                    // 右侧小行星被摧毁
                    stack.pop();
                }
            }
        }
        stack
    }
}
