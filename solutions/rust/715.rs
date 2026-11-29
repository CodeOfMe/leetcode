// 715. Range Module
struct RangeModule {
    x: Vec<i32>, // 存储成对的边界标记点
}

impl RangeModule {
    fn new() -> Self {
        RangeModule { x: Vec::new() }
    }

    // bisect_left / bisect_right
    fn bl(x: &[i32], v: i32) -> usize {
        let mut lo = 0usize;
        let mut hi = x.len();
        while lo < hi {
            let m = (lo + hi) / 2;
            if x[m] < v {
                lo = m + 1;
            } else {
                hi = m;
            }
        }
        lo
    }
    fn br(x: &[i32], v: i32) -> usize {
        let mut lo = 0usize;
        let mut hi = x.len();
        while lo < hi {
            let m = (lo + hi) / 2;
            if x[m] <= v {
                lo = m + 1;
            } else {
                hi = m;
            }
        }
        lo
    }

    // 用 add 替换 x[i:j]
    fn splice(x: &mut Vec<i32>, i: usize, j: usize, add: &[i32]) {
        let mut tmp: Vec<i32> = Vec::new();
        for k in 0..i {
            tmp.push(x[k]);
        }
        tmp.extend_from_slice(add);
        for k in j..x.len() {
            tmp.push(x[k]);
        }
        *x = tmp;
    }

    // 添加范围 [left, right)
    fn add_range(&mut self, left: i32, right: i32) {
        let i = Self::bl(&self.x, left);
        let j = Self::br(&self.x, right);
        let mut add: Vec<i32> = Vec::new();
        if i % 2 == 0 {
            add.push(left);
        }
        if j % 2 == 0 {
            add.push(right);
        }
        Self::splice(&mut self.x, i, j, &add);
    }

    // 查询 [left, right) 是否全部被覆盖
    fn query_range(&self, left: i32, right: i32) -> bool {
        let i = Self::br(&self.x, left);
        let j = Self::bl(&self.x, right);
        i == j && i % 2 == 1
    }

    // 移除范围 [left, right)
    fn remove_range(&mut self, left: i32, right: i32) {
        let i = Self::bl(&self.x, left);
        let j = Self::br(&self.x, right);
        let mut add: Vec<i32> = Vec::new();
        if i % 2 == 1 {
            add.push(left);
        }
        if j % 2 == 1 {
            add.push(right);
        }
        Self::splice(&mut self.x, i, j, &add);
    }
}
