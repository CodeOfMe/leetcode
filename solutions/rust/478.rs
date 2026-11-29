// 478. Random Point in a Circle
use std::cell::Cell;

// 保存圆心与半径。
// rand_point 用线性同余伪随机（检查环境无 rand crate）生成角度与 sqrt 缩放因子，
// 保证圆内均匀分布。
struct Solution {
    x: f64,
    y: f64,
    r: f64,
    tick: Cell<u64>,
}

impl Solution {
    fn next_rand(&self) -> f64 {
        let t = self.tick.get();
        let t = (t.wrapping_mul(1103515245).wrapping_add(12345)) & 0x7fffffff;
        self.tick.set(t);
        (t as f64) / (0x7fffffff as f64)
    }

    fn new(radius: f64, x_center: f64, y_center: f64) -> Self {
        Solution { x: x_center, y: y_center, r: radius, tick: Cell::new(1) }
    }

    fn rand_point(&self) -> Vec<f64> {
        let angle = self.next_rand() * 2.0 * std::f64::consts::PI; // random.uniform(0, 2*pi)
        let scale = self.next_rand().sqrt();                        // sqrt(random.uniform(0,1))
        vec![self.x + self.r * scale * angle.cos(), self.y + self.r * scale * angle.sin()]
    }
}
