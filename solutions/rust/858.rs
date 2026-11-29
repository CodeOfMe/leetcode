// 858. Mirror Reflection
impl Solution {
    // 模拟光束在镜子上的反射路径，返回光束最终所在的角编号（0、1 或 2）
    pub fn mirror_reflection(p: i32, q: i32) -> i32 {
        let mut side = 2; // 水平方向位置
        let mut up = 1;   // 垂直移动方向
        let mut h = 0;    // 当前高度
        loop {
            h += q * up;           // 更新光束高度
            side = (side + 1) % 2; // 水平方向翻转
            if side == 0 {
                side += 2;         // 回到最左面时恢复初始状态
            }
            if h < 0 {
                h = -h;            // 碰到底边，翻转垂直方向
                up = -up;
            } else if h > p {
                h = p - (h - p);   // 碰到上边，调整高度并翻转方向
                up = -up;
            }
            if h % p == 0 { // 到达底部或顶部
                if h != 0 {
                    return side;
                }
                return 0;
            }
        }
    }
}
