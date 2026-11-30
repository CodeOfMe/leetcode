// 406. Queue Reconstruction by Height
impl Solution {
    // 重建队列：按身高降序、k 升序排序后，逐个把人放到第 (k+1) 个空位（或与本人同高）
    pub fn reconstruct_queue(mut people: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let n = people.len();
        // 用 [0,0] 表示空位（身高为正整数），与 Python 里的 0 占位一致
        let mut arr: Vec<Vec<i32>> = vec![vec![0, 0]; n];

        // 首先按高度降序排序，如果高度相同则按 k 升序排序
        people.sort_by(|a, b| {
            if a[0] != b[0] {
                b[0].cmp(&a[0])
            } else {
                a[1].cmp(&b[1])
            }
        });

        for p in &people {
            let (h, k) = (p[0], p[1]);
            let mut cnt = 0;
            // 找到合适的位置插入当前人
            for i in 0..n {
                if arr[i][0] == 0 || arr[i][0] == h {
                    cnt += 1;
                    if cnt == k + 1 {
                        arr[i] = vec![h, k];
                    }
                }
            }
        }
        arr
    }
}
