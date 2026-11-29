// 699. Falling Squares
impl Solution {
    // 维护按左边界有序的位置数组 pos 与对应高度数组 height，用二分定位覆盖区间
    pub fn falling_squares(positions: Vec<Vec<i32>>) -> Vec<i32> {
        let mut pos: Vec<i32> = vec![0];
        let mut height: Vec<i32> = vec![0];
        let mut res: Vec<i32> = Vec::new();
        let mut max_h = 0;

        for p in &positions {
            let left = p[0];
            let side = p[1];
            let i = Self::upper_bound(&pos, left); // bisect_right(pos, left)
            let j = Self::lower_bound(&pos, left + side); // bisect_left(pos, left+side)
            let mut high = 0;
            // i = bisect_right(pos, left) 恒 >= 1（pos 以 0 开头且坐标非负），故 i-1 不溢出
            if i >= 1 {
                for a in (i - 1)..j {
                    if height[a] > high {
                        high = height[a];
                    }
                }
            }
            high += side;

            let last_h = height[j - 1];
            // 用 [left, left+side] / [high, last_h] 替换区间 [i, j)
            let mut new_pos = Vec::new();
            let mut new_h = Vec::new();
            for a in 0..i {
                new_pos.push(pos[a]);
                new_h.push(height[a]);
            }
            new_pos.push(left);
            new_h.push(high);
            new_pos.push(left + side);
            new_h.push(last_h);
            for a in j..pos.len() {
                new_pos.push(pos[a]);
                new_h.push(height[a]);
            }
            pos = new_pos;
            height = new_h;

            if high > max_h {
                max_h = high;
            }
            res.push(max_h);
        }
        res
    }

    fn lower_bound(pos: &Vec<i32>, x: i32) -> usize {
        let (mut lo, mut hi) = (0usize, pos.len());
        while lo < hi {
            let mid = (lo + hi) / 2;
            if pos[mid] < x {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo
    }

    fn upper_bound(pos: &Vec<i32>, x: i32) -> usize {
        let (mut lo, mut hi) = (0usize, pos.len());
        while lo < hi {
            let mid = (lo + hi) / 2;
            if pos[mid] <= x {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo
    }
}
