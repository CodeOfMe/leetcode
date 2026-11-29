// 780. Reaching Points
impl Solution {
    pub fn reaching_points(sx: i32, sy: i32, tx: i32, ty: i32) -> bool {
        // 当 sx 小于 tx 且 sy 小于 ty 时，通过取模操作逐步缩小 tx 和 ty。
        let (mut sx, mut sy, mut tx, mut ty) = (sx, sy, tx, ty);
        while sx < tx && sy < ty {
            // 用取余更新 tx、ty，确保 tx >= sx 且 ty >= sy。
            if tx > ty {
                tx %= ty;
            } else {
                ty %= tx;
            }
        }
        // 检查最终 tx、ty 是否满足条件：tx 等于 sx 且 (ty - sy) 能被 sx 整除，
        // 或 ty 等于 sy 且 (tx - sx) 能被 sy 整除。
        (sx == tx && (ty - sy) % sx == 0) || (sy == ty && (tx - sx) % sy == 0)
    }
}
