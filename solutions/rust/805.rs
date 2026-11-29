// 805. Split Array With Same Average
use std::collections::HashMap;

impl Solution {
    pub fn split_array_same_average(a: Vec<i32>) -> bool {
        // 判断能否把数组分成两个非空子集使平均数相同。
        // 枚举左子集大小 i，目标和 target = sum*i/n 为整数时才尝试搜索。
        let n = a.len();
        let sum: i64 = a.iter().map(|&x| x as i64).sum();
        let mut not_found: HashMap<(i64, usize), usize> = HashMap::new();

        for i in 1..=(n / 2) {
            // 仅当 sum*i 能被 n 整除时 target 才是整数
            if (sum * i as i64) % n as i64 == 0 {
                let target = (sum * i as i64) / n as i64;
                if find(&a, target, i, 0, n, &mut not_found) {
                    return true;
                }
            }
        }
        false
    }
}

/// 在 a 中从下标 i 起选 k 个元素使和为 target。not_found 记录失败的状态做剪枝。
fn find(
    a: &Vec<i32>,
    target: i64,
    k: usize,
    i: usize,
    n: usize,
    not_found: &mut HashMap<(i64, usize), usize>,
) -> bool {
    if let Some(&low) = not_found.get(&(target, k)) {
        if low <= i {
            return false;
        }
    }
    if k == 0 {
        return target == 0;
    }
    if k + i > n {
        return false;
    }
    let res = find(a, target - a[i] as i64, k - 1, i + 1, n, not_found)
        || find(a, target, k, i + 1, n, not_found);
    if !res {
        let cur = not_found.get(&(target, k)).copied().unwrap_or(n);
        not_found.insert((target, k), cur.min(i));
    }
    res
}
