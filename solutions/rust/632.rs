// 632. Smallest Range Covering Elements from K Lists
impl Solution {
    // 反复在当前各子数组末尾元素里找最大/最小，记录最大值所在下标并弹出末尾，
    // 某子数组弹空即返回 [L,R]。用 sz 记录逻辑长度，忠实还原 Python。
    pub fn smallest_range(nums: Vec<Vec<i32>>) -> Vec<i32> {
        let k = nums.len();
        let mut sz: Vec<usize> = nums.iter().map(|v| v.len()).collect();
        let (mut l, mut r): (i32, i32) = (0, 0);
        let mut have = false;
        loop {
            let mut mn = nums[0][sz[0] - 1];
            let mut mx = mn;
            let mut ind: Vec<usize> = vec![0];
            for i in 1..k {
                let v = nums[i][sz[i] - 1];
                if v > mx {
                    mx = v;
                    ind = vec![i];
                } else if v == mx {
                    ind.push(i);
                } else if v < mn {
                    mn = v;
                }
            }
            if !have || mx - mn <= r - l {
                l = mn;
                r = mx;
                have = true;
            }
            for &j in &ind {
                sz[j] -= 1;
                if sz[j] == 0 {
                    return vec![l, r];
                }
            }
        }
    }
}
