// 768. Max Chunks To Make Sorted II
impl Solution {
    // 忠实还原 Python 思路（原 py 里 check 数组未声明，这里补上）：
    // check[i][0] = 以 i 结尾的前缀最大值；check[i][1] = 以 i 之后开始的子数组最小值（不含 arr[i]）。
    // 当 check[i][0] <= check[i][1] 时，i 处可以切一刀，统计可分块数。
    pub fn max_chunks_to_sorted(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut pre_max = vec![0; n];
        let mut suf_min = vec![0; n];

        let mut mx = 0;
        for i in 0..n {
            if arr[i] > mx {
                mx = arr[i];
            }
            pre_max[i] = mx; // 以 i 结尾的子数组最大值
        }

        let mut mn = 1_000_000_000;
        for i in (0..n).rev() {
            suf_min[i] = mn; // 以 i 之后开始的子数组最小值（不含 arr[i]）
            if arr[i] < mn {
                mn = arr[i];
            }
        }

        let mut res = 0;
        for i in 0..n {
            if pre_max[i] <= suf_min[i] {
                res += 1;
            }
        }
        res
    }
}
