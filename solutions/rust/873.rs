// 873. Length of Longest Fibonacci Subsequence
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn len_longest_fib_subseq(a: Vec<i32>) -> i32 {
        // 初始化变量：数组长度，哈希对存储，结果值初始化为 0，一个集合用于快速查找元素是否存在
        let n = a.len();
        let mut pair: HashMap<(i32, i32), i32> = HashMap::new();
        let mut res = 0i32;
        let mut back: HashSet<i32> = HashSet::new();

        for i in 0..n {
            // 将当前数字加入集合中
            back.insert(a[i]);
            let mut j = i + 1;
            let mx = 2i64 * a[i] as i64;

            while j < n && (a[j] as i64) < mx {
                let v = if let Some(&prev) = pair.get(&(a[j] - a[i], a[i])) {
                    // 如果存在，则更新这对的值为原来的值加 1
                    prev + 1
                } else {
                    // 如果不存在，但当前两个元素之差在集合中，初始化长度为 3；否则初始为 2
                    if back.contains(&(a[j] - a[i])) {
                        3
                    } else {
                        2
                    }
                };
                pair.insert((a[i], a[j]), v);

                // 更新结果值为当前最大长度
                if v > res {
                    res = v;
                }
                j += 1;
            }
        }

        // 返回结果，如果最长斐波那契子序列长度大于 2，则返回该长度；否则返回 0
        if res > 2 {
            res
        } else {
            0
        }
    }
}
